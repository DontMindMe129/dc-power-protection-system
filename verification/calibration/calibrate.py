"""Hiệu chuẩn một board: đọc log UART, hỏi số trên đồng hồ, in ra dòng cho board_cal.c.

    python calibrate.py COM5 board1           hiệu chuẩn (board chưa có trong board_cal.c)
    python calibrate.py COM5 board1 --check   kiểm tra sai số sau khi nạp firmware mới

Cần: pyserial; USB-UART nối PA9 (TX của board) và GND, 115200 8N1; nguồn chỉnh được;
tải chỉnh được; đồng hồ. Sai số cho phép là 50 mV ở 15 V (0,33 %), nên đồng hồ phải
chính xác hơn thế nhiều: loại ±0,5 % không đủ để hiệu chuẩn.

Log của board chưa hiệu chuẩn dùng VREFINT 1200 mV, hệ số 1, offset 0. Cả ba số đo tỉ lệ
thuận với VREFINT, nên đổi VREFINT được ngay trên số đã ghi: chỉ cần nạp firmware một lần.
"""
import argparse
import datetime
import pathlib
import re
import sys
import time

SAMPLES = 10            # board gửi 1 dòng meas mỗi giây
VREF_DEFAULT = 1200     # measure_cal_default()
RESULTS = pathlib.Path(__file__).resolve().parents[1] / "results"

MEAS = re.compile(r"meas vin=(-?\d+) vload=(-?\d+) i=(-?\d+) vdd=(-?\d+) valid=([01]) out=([01])\s*$")
CAL = re.compile(r"cal: (?:DEFAULT uid (0x[0-9a-f]{8}) (0x[0-9a-f]{8}) (0x[0-9a-f]{8})|(\S+))\s*$")

# Log dao động quá mức này trong 10 giây thì nguồn hoặc tải chưa ổn định. Ước lượng, chỉnh lại
# theo nhiễu thật: 1 nấc ADC của VREFINT đã làm số đo ở 14 V đổi khoảng 10 mV.
MAX_SPREAD = {"vin": 100, "vload": 100, "i": 60, "vdd": 30}


class CalError(Exception):
    """Lỗi làm dừng phiên hiệu chuẩn, có câu giải thích cho người dùng."""


def read_line(link):
    return link.readline().decode("ascii", "replace").strip()


def wait_boot(link, ask, say):
    """Trả về (uid, tên): uid nếu board đang dùng giá trị mặc định, tên nếu đã hiệu chuẩn."""
    ask("Nhấn Enter, rồi nhấn nút RESET trên board trong vòng 30 giây. ")
    link.reset_input_buffer()
    end = time.monotonic() + 30
    while time.monotonic() < end:
        m = CAL.search(read_line(link))
        if m:
            say("  " + m[0])
            return (None, m[4]) if m[4] else (m.group(1, 2, 3), None)
    raise CalError("Không thấy dòng 'cal:' sau khi reset. Kiểm tra dây PA9, GND và cổng COM.")


def collect(link):
    """Trung bình SAMPLES dòng meas khi đầu ra đang bật. ValueError: thử lại được."""
    link.reset_input_buffer()
    read_line(link)     # dòng đầu có thể bị cụt
    rows = []
    end = time.monotonic() + 3 * SAMPLES
    while len(rows) < SAMPLES:
        if time.monotonic() > end:
            raise ValueError(f"chỉ nhận được {len(rows)}/{SAMPLES} dòng đo hợp lệ")
        m = MEAS.search(read_line(link))
        if not m or m[5] == "0":
            continue
        if m[6] == "0":
            raise ValueError("tải đang tắt. Nếu màn hình báo FAULT thì giữ MENU/OK 1 giây, rồi nhấn ON/OFF")
        rows.append([int(x) for x in m.group(1, 2, 3, 4)])
    out = {}
    for name, col in zip(("vin", "vload", "i", "vdd"), zip(*rows)):
        if max(col) - min(col) > MAX_SPREAD[name]:
            raise ValueError(f"{name} dao động {min(col)}..{max(col)}, chờ nguồn và tải ổn định")
        out[name] = sum(col) / len(col)
    return out


def measure(link, ask, say, setup):
    """Hướng dẫn một điểm đo, lặp lại cho tới khi log ổn định."""
    say("\n" + setup)
    while True:
        ask("  Xong thì nhấn Enter, rồi giữ nguyên khoảng 10 giây. ")
        try:
            log = collect(link)
        except ValueError as e:
            say(f"  Chưa được: {e}.")
            continue
        say("  Board đo: vin={vin:.0f} vload={vload:.0f} i={i:.0f} vdd={vdd:.0f}".format(**log))
        return log


def ask_ref(ask, say, what, unit, lo, hi):
    """Số trên đồng hồ, trả về mV hoặc mA. lo, hi bắt lỗi gõ nhầm và sai đơn vị."""
    while True:
        text = ask(f"  {what} ({unit}): ").strip().replace(",", ".")
        try:
            value = float(text) * 1000
        except ValueError:
            say("  Cần một con số, ví dụ 6,012.")
            continue
        if lo <= value <= hi:
            return value
        say(f"  Số phải nằm trong {lo / 1000:g} đến {hi / 1000:g} {unit}. Kiểm tra lại điểm đo.")


def two_point(log1, ref1, log2, ref2, max_gain_err, max_offset, name):
    """(hệ số ppm, offset) sao cho ref = log * hệ số + offset."""
    gain = (ref2 - ref1) / (log2 - log1) if log2 != log1 else 0
    offset = ref1 - log1 * gain
    if abs(gain - 1) > max_gain_err or abs(offset) > max_offset:
        raise CalError(f"{name}: hệ số {gain:.4f}, offset {offset:.0f} vượt xa dung sai linh kiện. "
                       "Có thể đọc nhầm đồng hồ, đo sai chỗ hoặc mạch đo lỗi; chưa dùng được kết quả.")
    return round(gain * 1e6), round(offset)


def compute(rail_ref, rail_log, volt, curr):
    """volt: [(log, vin_ref, vload_ref)] x2; curr: [(log, i_ref)] x2. Log ở giá trị mặc định."""
    vref = round(VREF_DEFAULT * rail_ref / rail_log)
    if not 1140 <= vref <= 1280:    # datasheet 1160..1260, thêm sai số đồng hồ
        raise CalError(f"VREFINT tính ra {vref} mV, ngoài dải 1160-1260 mV của STM32F103. Đo lại chân 3,3 V.")
    k = vref / VREF_DEFAULT
    (a, a_in, a_load), (b, b_in, b_load) = volt
    (c, c_ref), (d, d_ref) = curr
    # Giới hạn: điện trở chia 1 % (tối đa 1,8 %); shunt, INA180 và cầu chia (tối đa ~3 %).
    vin = two_point(a["vin"] * k, a_in, b["vin"] * k, b_in, 0.03, 100, "V_in")
    vload = two_point(a["vload"] * k, a_load, b["vload"] * k, b_load, 0.03, 100, "V_load")
    i = two_point(c["i"] * k, c_ref, d["i"] * k, d_ref, 0.06, 100, "I_load")
    return vref, vin, vload, i


def c_row(uid, name, vref, vin, vload, i):
    return (f'    {{ {{ {uid[0]}u, {uid[1]}u, {uid[2]}u }}, "{name}",\n'
            f"      {{ .vrefint_mv     = {vref},\n"
            f"        .vin_gain_ppm   = {vin[0]}, .vin_offset_mv   = {vin[1]},\n"
            f"        .vload_gain_ppm = {vload[0]}, .vload_offset_mv = {vload[1]},\n"
            f"        .i_gain_ppm     = {i[0]}, .i_offset_ma     = {i[1]} }} }},")


def calibrate(link, ask, say, name):
    say("Chuẩn bị: nguồn 6 V, tải nhẹ (dưới khoảng 0,1 A).")
    uid, known = wait_boot(link, ask, say)
    if uid is None:
        raise CalError(f"Board này đang dùng bộ hiệu chuẩn '{known}'. Muốn làm lại thì xóa dòng đó "
                       "trong board_cal.c, nạp lại firmware rồi chạy lại.")

    say("\nVào menu chọn profile ELECTRONIC rồi Apply: khi chưa hiệu chuẩn, V_drop tính ra có thể\n"
        "lệch tới khoảng 0,5 V và profile RESISTIVE sẽ ngắt.")
    volt = []
    for target, lo, hi in ((6, 5500, 6500), (14, 13500, 14500)):
        log = measure(link, ask, say, f"Chỉnh nguồn {target} V, bật tải (tải nhẹ).")
        if target == 6:
            rail_log = log["vdd"]
            rail_ref = ask_ref(ask, say, "Đồng hồ ở chân 3,3 V của Blue Pill", "V", 3000, 3600)
        volt.append((log,
                     ask_ref(ask, say, "Đồng hồ ở cọc nguồn vào (J1)", "V", lo, hi),
                     ask_ref(ask, say, "Đồng hồ ở cọc ra tải (J2)", "V", lo - 300, hi)))
    curr = []
    say("\nTắt tải, mắc ampe kế nối tiếp với tải. Không dùng điểm 0 A: ngõ ra INA180 không xuống tới 0 V.")
    for target, vin, lo, hi in (("0,25", "5,5", 150, 300), ("0,8", "8,3", 750, 850)):
        log = measure(link, ask, say, f"Tải khoảng {target} A (nguồn khoảng {vin} V nếu dùng bộ tải trong test-plan.md), bật tải.")
        curr.append((log, ask_ref(ask, say, "Ampe kế", "A", lo, hi)))

    result = compute(rail_ref, rail_log, volt, curr)
    row = c_row(uid, name, *result)
    say("\nThêm dòng này vào bảng boards[] trong firmware/src/platform/board_cal.c:\n\n" + row +
        f"\n\nBuild, nạp, rồi chạy lại với --check. Log khởi động phải báo 'cal: {name}'.")

    lines = [f"# Hiệu chuẩn board {name}", "", f"UID: {' '.join(uid)}", "",
             "Số liệu ghi ở giá trị mặc định (VREFINT 1200 mV, hệ số 1, offset 0). Đơn vị mV, mA.", "",
             "| Điểm | Board đo | Đồng hồ |", "| --- | --- | --- |",
             f"| Rail 3,3 V | {rail_log:.1f} | {rail_ref:.1f} |"]
    for log, vin, vload in volt:
        lines += [f"| V_in | {log['vin']:.1f} | {vin:.1f} |", f"| V_load | {log['vload']:.1f} | {vload:.1f} |"]
    lines += [f"| I_load | {log['i']:.1f} | {ref:.1f} |" for log, ref in curr]
    return lines + ["", "```c", row, "```"], True


def check(link, ask, say, name):
    say("Chuẩn bị: nguồn 5 V, tải nhẹ (dưới khoảng 0,1 A). RV1 phải được chỉnh trước (OVP ~16 V):\n"
        "khi chưa chỉnh, OVP có thể ngắt ngay từ 14,8 V.")
    _, known = wait_boot(link, ask, say)
    if known != name:
        raise CalError(f"Board báo '{known or 'cal: DEFAULT'}', không phải '{name}'. "
                       "Kiểm tra dòng trong board_cal.c và đã nạp firmware mới chưa.")
    rows = []
    for target in (5, 10, 15):
        log = measure(link, ask, say, f"Chỉnh nguồn {target} V (không quá 15 V), bật tải (tải nhẹ).")
        lo, hi = max(target * 1000 - 300, 4900), min(target * 1000 + 300, 15050)
        vin = ask_ref(ask, say, "Đồng hồ ở cọc nguồn vào (J1)", "V", lo, hi)
        vload = ask_ref(ask, say, "Đồng hồ ở cọc ra tải (J2)", "V", lo - 300, hi)
        rows += [("V_in", log["vin"], vin, 50, "PR-PERF-04"),
                 ("V_load", log["vload"], vload, 50, "PR-PERF-05"),
                 ("V_drop", log["vin"] - log["vload"], vin - vload, 100, "PR-PERF-07")]
    log = measure(link, ask, say, "Tắt tải, mắc ampe kế nối tiếp. Tải khoảng 0,5 A (20 ohm, nguồn khoảng 10,3 V), bật tải.")
    rows.append(("I_load", log["i"], ask_ref(ask, say, "Ampe kế", "A", 400, 600), 50, "PR-PERF-06"))

    lines = [f"# Kiểm tra sau hiệu chuẩn board {name}", "",
             "Kiểm tra nhanh, không thay cho TS-HW-04, 05. Đơn vị mV, mA.", "",
             "| Đại lượng | Board đo | Đồng hồ | Sai số | Cho phép | Kết quả |",
             "| --- | --- | --- | --- | --- | --- |"]
    ok = True
    for what, got, ref, limit, pr in rows:
        good = abs(got - ref) <= limit
        ok = ok and good
        lines.append(f"| {what} | {got:.1f} | {ref:.1f} | {got - ref:+.1f} | ±{limit} ({pr}) "
                     f"| {'đạt' if good else '**KHÔNG ĐẠT**'} |")
    say("\n" + "\n".join(lines[4:]))
    say("\nĐạt ở mọi điểm đã đo." if ok else "\nCó điểm không đạt: kiểm tra đồng hồ và điểm đo, rồi hiệu chuẩn lại.")
    return lines, ok


def save(lines, name, kind):
    now = datetime.datetime.now()
    path = RESULTS / f"{now:%Y-%m-%d-%H%M%S}-{kind}-{name}.md"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return path


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    p = argparse.ArgumentParser(description="Hiệu chuẩn kênh đo của một board qua log UART.")
    p.add_argument("port", help="cổng nối với board, ví dụ COM5")
    p.add_argument("name", help="tên board: chữ, số, '-' hoặc '_', ví dụ board1")
    p.add_argument("--check", action="store_true", help="kiểm tra sai số sau khi đã nạp giá trị mới")
    args = p.parse_args()
    if not re.fullmatch(r"[A-Za-z0-9_-]{1,20}", args.name) or args.name == "DEFAULT":
        p.error("tên board chỉ gồm chữ không dấu, số, '-' hoặc '_', tối đa 20 ký tự")

    import serial   # chỉ cần khi có board thật
    try:
        with serial.Serial(args.port, 115200, timeout=1) as link:
            lines, ok = (check if args.check else calibrate)(link, input, print, args.name)
    except (CalError, serial.SerialException) as e:
        sys.exit(f"\nDỪNG: {e}")
    except (KeyboardInterrupt, EOFError):
        sys.exit("\nĐã hủy, chưa lưu gì.")
    print("\nĐã lưu số liệu:", save(lines, args.name, "check" if args.check else "cal"))
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
