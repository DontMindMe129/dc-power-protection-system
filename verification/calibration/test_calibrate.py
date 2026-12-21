"""Chạy calibrate.py với một board giả có sai số linh kiện. Không cần phần cứng: python test_calibrate.py

Board giả quy đổi ADC đúng như firmware/src/logic/measure.c (cùng phép chia làm tròn).
"""
import re

import calibrate as cal


def div_round(num, den):
    return (num + den // 2) // den if num >= 0 else -((-num + den // 2) // den)


class FakeBoard:
    """Vừa là cổng serial, vừa là người thao tác: ask() đổi nguồn, tải theo lời nhắc."""

    def __init__(self, vref=1238.0, div_in=7.71, div_load=7.50, i_gain=0.612, i_off=9.0, cal_row=None,
                 name=None, out=1):
        self.hw = (vref, div_in, div_load, i_gain, i_off)
        self.cal, self.name, self.out = cal_row or (1200, (1000000, 0), (1000000, 0), (1000000, 0)), name, out
        self.vin, self.i, self.boot, self.n, self.said = 6000.0, 60.0, False, 0, []

    def reset_input_buffer(self):
        self.n = 0

    def readline(self):
        self.n += 1
        if self.boot:
            self.boot = False
            return (f"[5] cal: {self.name}\r\n" if self.name else
                    "[5] cal: DEFAULT uid 0x066dff53 0x52846788 0x67123456\r\n").encode()
        if self.n % 4 == 1:
            return b"=1 out=1\r\n"                      # dòng cụt
        vref, div_in, div_load, i_gain, i_off = self.hw
        rail = 3271.0
        noise = (self.n % 3 - 1) * 2.0                  # mV ở chân ADC
        adc = lambda mv: round((mv + noise) * 4095 / rail)
        raw_ref = round(vref * 4095 / rail)
        c_ref, g_in, g_load, g_i = self.cal

        def conv(raw, num, den, g):
            return div_round(div_round(raw * c_ref * num, raw_ref * den) * g[0], 1000000) + g[1]

        self.rail, self.vload = rail, self.vin - self.i * 0.05
        vin = conv(adc(self.vin / div_in), 76, 10, g_in)
        vload = conv(adc(self.vload / div_load), 76, 10, g_load)
        i = conv(adc((self.i + i_off) * i_gain), 10, 6, g_i)
        return (f"[{self.n}] meas vin={vin} vload={vload} i={i} vdd={div_round(c_ref * 4095, raw_ref)} "
                f"valid=1 out={self.out}\r\n").encode()

    def say(self, text):
        self.said.append(text)
        if m := re.search(r"(?:Chỉnh nguồn|Nguồn) (\d+) V", text):
            self.vin = int(m[1]) * 1000 + 12.0          # nguồn không bao giờ đúng tròn số
        if m := re.search(r"Tải khoảng (0,\d+) A", text):
            self.i = float(m[1].replace(",", ".")) * 1000 - 3

    def ask(self, prompt):
        if "RESET" in prompt:
            self.boot = True
            return ""
        for key, value in (("3,3 V", "rail"), ("J1", "vin"), ("J2", "vload"), ("Ampe", "i")):
            if key in prompt:
                return f"{getattr(self, value) / 1000:.3f}".replace(".", ",")
        return ""


def parse_row(text):
    n = [int(x) for x in re.findall(r"= (-?\d+)", text)]
    return n[0], (n[1], n[2]), (n[3], n[4]), (n[5], n[6])


def rejects(exc, fn, *args):
    try:
        fn(*args)
    except exc:
        return True
    return False


# Trước hiệu chuẩn thì sai nhiều, sau hiệu chuẩn thì đạt PR-PERF-04..07, ở nhiều tổ hợp sai số.
for hw in ({}, dict(vref=1165, div_in=7.48, div_load=7.72, i_gain=0.584, i_off=-12),
           dict(vref=1255, div_in=7.6, div_load=7.6, i_gain=0.6, i_off=0)):
    b = FakeBoard(**hw)
    lines, _ = cal.calibrate(b, b.ask, b.say, "board1")
    row = parse_row("\n".join(lines).split("```c")[1])
    assert abs(row[0] - b.hw[0]) <= 2, row
    _, ok = cal.check(*(lambda n: (n, n.ask, n.say))(FakeBoard(cal_row=row, name="board1", **hw)), "board1")
    assert ok, (hw, row)
    _, ok = cal.check(*(lambda n: (n, n.ask, n.say))(FakeBoard(name="board1", **hw)), "board1")
    assert not ok, "giá trị mặc định phải bị báo không đạt"

# Board đã hiệu chuẩn, sai tên, tải tắt, mạch lỗi, gõ nhầm.
b = FakeBoard(name="board1")
assert rejects(cal.CalError, cal.calibrate, b, b.ask, b.say, "board1")
b = FakeBoard()
assert rejects(cal.CalError, cal.check, b, b.ask, b.say, "board1")
assert rejects(ValueError, cal.collect, FakeBoard(out=0))
b = FakeBoard(div_in=8.4)
assert rejects(cal.CalError, cal.calibrate, b, b.ask, b.say, "board1")
answers = iter(["", "abc", "6012", "14,0", "6,012"])
assert cal.ask_ref(lambda _: next(answers), lambda _: None, "x", "V", 5500, 6500) == 6012

print("OK")
