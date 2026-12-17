# Phát xung đóng tải thử

Chương trình cho con Blue Pill **dư**, không nạp vào board bảo vệ. Mỗi lần nhấn RESET, sau khoảng 1 giây nó phát đúng một xung 3,3 V để module MOSFET D4184 đóng tải.

| Blue Pill dư | Module D4184 | Độ dài xung | Dùng cho |
| --- | --- | --- | --- |
| PB0 | PWM | 20 ms | TS-IN-03 (HW_OCP), TS-IN-04 ngắt theo mức |
| PB1 | PWM | 2 s | TS-IN-04 ngắt theo thời gian, không dùng ở 3 A |
| GND | GND phía tín hiệu | — | — |

Chỉ cắm một trong hai chân PB0, PB1. Cấp nguồn qua USB; không nối GND của Blue Pill dư với GND của board bảo vệ. Cấp nguồn hoặc nạp chương trình không phát xung. LED trên Blue Pill sáng trong 2 s phát xung, dù đang dùng chân nào.

## Build và nạp

Chạy ở thư mục gốc của repo. Trước khi nạp, rút nguồn board bảo vệ và chỉ nối ST-Link với Blue Pill dư.

```powershell
arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -Os -Wall -Wextra -ffunction-sections -DSTM32F103xB -Ifirmware/Drivers/CMSIS/Include -Ifirmware/Drivers/CMSIS/Device/ST/STM32F1xx/Include "-Tfirmware/STM32F103xx_FLASH.ld" --specs=nano.specs --specs=nosys.specs "-Wl,--gc-sections" verification/load_pulse/load_pulse.c firmware/startup_stm32f103xb.s -o verification/load_pulse/load_pulse.elf
```

Các dòng cảnh báo `_close`, `_lseek`, `_read`, `_write` là bình thường, chương trình không dùng các hàm đó.

```powershell
STM32_Programmer_CLI -c port=SWD -w verification/load_pulse/load_pulse.elf -v -rst
```

## Thử trước khi dùng

Nối module với tải 20 Ω và nguồn 12 V, chưa qua board bảo vệ. Nhấn RESET khi cắm PB1: tải phải có điện khoảng 2 s rồi tắt. Nếu tải không đóng, đo PB1 có lên khoảng 3,3 V không.
