"""Ghi log UART của board ra màn hình và nối thêm vào một file, kèm giờ máy tính.

    python verification/uart_log.py COM5 verification/results/session-1/uart.txt

Ctrl+C để dừng. Phải dừng trước khi chạy calibrate.py vì hai chương trình dùng chung cổng.
"""
import datetime
import pathlib
import sys

import serial


def copy_lines(link, out, echo=print):
    raw = link.readline()
    if raw:
        line = f"{datetime.datetime.now():%H:%M:%S.%f}"[:-3] + " " + raw.decode("ascii", "replace").strip()
        echo(line)
        out.write(line + "\n")
        out.flush()     # mất điện hay rút dây vẫn còn dữ liệu


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    path = pathlib.Path(sys.argv[2])
    path.parent.mkdir(parents=True, exist_ok=True)
    try:
        with serial.serial_for_url(sys.argv[1], 115200, timeout=1) as link, path.open("a", encoding="utf-8") as out:
            while True:
                copy_lines(link, out)
    except KeyboardInterrupt:
        print("Đã dừng.")
    except serial.SerialException as e:
        sys.exit(f"DỪNG: {e}")
