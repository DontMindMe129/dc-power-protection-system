# Test plan cho phiên đo trên board

Tám test cốt lõi, chọn từ [Test Specification](../docs/test-specification.md) cho vừa quy mô bài tập lớn. Board được **hàn ngay tại chỗ** trước khi đo. Phiên đo chỉ thu dữ liệu, phân tích làm sau.

Ba điều cần chứng minh: **mạch đo đúng, ngắt kịp khi có sự cố, và không tự bật lại.**

| # | Test | Trả lời câu hỏi | Dụng cụ |
| --- | --- | --- | --- |
| 1 | Nguồn nội bộ | Mạch có tự nuôi được mình ở 5–15 V không? | Đồng hồ |
| 2 | Sai số đo | Số trên màn hình có đúng không? | Đồng hồ |
| 3 | Sụt áp qua board | Board có làm hao áp của tải không? | Đồng hồ |
| 4 | Ngắt theo điện áp vào | Nguồn quá thấp hoặc quá cao thì có ngắt không? | Đồng hồ |
| 5 | Ngắt quá dòng bằng phần mềm | Có ngắt trong 10 ms không? | Máy hiện sóng |
| 6 | Ngắt quá dòng bằng phần cứng | Ngưỡng có trong 2–2,5 A và ngắt trong 100 µs không? | Máy hiện sóng |
| 7 | Giữ lỗi và phục hồi | Sau sự cố, tải có tự bật lại không? | Nhìn OLED |
| 8 | Tải thật | Dùng với điện trở, tụ, quạt có được không? | Máy hiện sóng, nhìn OLED |

> Cách dùng: làm mục 1 và 2 trước ngày mượn. Trong ngày đo chỉ cần mở mục 4 và làm lần lượt từ trên xuống. Mục 3 là các thao tác lặp lại, đọc một lần trước khi đi.
>
> Quy trình này chưa chạy thử trên board thật. Các mức dòng, áp được tính từ giá trị linh kiện, nên mỗi test đều có dòng "Hợp lệ khi" hoặc "Nếu" để biết số đo có dùng được không.
>
> Còn dư thời gian thì lấy thêm bước từ [bản đầy đủ 29 bước](test-plan-full.md).

## 1. Đồ cần chuẩn bị

Giá và tồn kho tra trên Thegioiic ngày 2026-12-15, cần xem lại khi đặt.

### 1.1. Linh kiện cho bộ tải

| Có | Món | Cần | Dự phòng | Giá mỗi cái | Dùng để |
| --- | --- | --- | --- | --- | --- |
| [ ] | [Điện trở nhôm 5 Ω/50 W](https://www.thegioiic.com/dien-tro-vo-nhom-5-ohm-50w-5) | 2 | 1 | 18.240 đ | Tải 0,8 A đến 3 A |
| [ ] | [Điện trở nhôm 20 Ω/100 W](https://www.thegioiic.com/dien-tro-vo-nhom-20-ohm-100w-5) | 1 | 0 | 28.500 đ | Hiệu chuẩn 0,25 A; tải đi kèm tụ 100 µF |
| [ ] | [Module MOSFET D4184, có cách ly](https://www.thegioiic.com/d4184-mach-cong-suat-mosfet-40v-50a) | 1 | 1 | 12.540 đ | Đóng tải nhanh. Domino và hàng chân có thể phải tự hàn |
| [ ] | [Điện trở sứ 0,1 Ω/5 W](https://www.thegioiic.com/dien-tro-su-0-1-ohm-5w-5) | 1 | 1 | 1.710 đ | Đo dòng bằng máy hiện sóng. Sai số 5%, phải đo lại giá trị thật |
| [ ] | [Điện trở sứ 220 Ω/5 W](https://www.thegioiic.com/dien-tro-su-220-ohm-5w-5) | 1 | 0 | 1.710 đ | Tải nhẹ dưới 0,1 A |
| [ ] | [Tụ hóa 100 µF/35 V](https://www.thegioiic.com/tu-hoa-100uf-35v-6-3x12mm-xuyen-lo) | 1 | 1 | 684 đ | Tải cho profile ELECTRONIC |
| [ ] | [Quạt 9225 12 V, tối đa 0,2 A](https://www.thegioiic.com/quat-sqgiun-9225-12vdc-92x92x25mm) | 1 | 0 | 25.080 đ | Tải cho profile FAN |

Cộng: 106.704 đ, tính cả dự phòng là 139.878 đ.

### 1.2. Dây và phụ kiện

| Có | Món | Số lượng | Giá mỗi đơn vị | Dùng để |
| --- | --- | --- | --- | --- |
| [ ] | [Dây điện 0,75 mm² đỏ](https://www.thegioiic.com/day-dien-don-nhieu-loi-dong-rv-0-75-0-75mm2-mau-do) | 2 m | 7.524 đ | Đường dòng lớn, dây cực dương |
| [ ] | [Dây điện 0,75 mm² đen](https://www.thegioiic.com/day-dien-don-nhieu-loi-dong-rv-0-75-0-75mm2-mau-den) | 2 m | 7.524 đ | Đường dòng lớn, dây cực âm |
| [ ] | [Cầu đấu TB-1512, 12 cực 15 A](https://www.thegioiic.com/tb-1512-cau-dau-dien-terminal-khoi-tu-dien-12-cuc-15a-600v-co-day-0-5-1-5mm2) | 1 | 11.970 đ | Nối và đổi cách ghép điện trở, không dùng breadboard |
| [ ] | [Dây cắm cái–cái 20 cm](https://www.thegioiic.com/day-be-cai-cai-dai-20cm) | 10 sợi | 513 đ | UART, dây xung, ST-Link |
| [ ] | [Dây kẹp cá sấu 2 đầu, 50 cm](https://www.thegioiic.com/day-kep-ca-sau-2-dau-dai-50cm-mau-ngau-nhien) | 4 sợi | 2.850 đ | Chỉ để đo áp và tải nhẹ. Mạch dòng lớn và ampe kế dùng dây 0,75 mm² |
| [ ] | [Cầu chì ống F4A 5 × 20 mm](https://www.thegioiic.com/cau-chi-ong-thuy-tinh-4a-5x20mm-toc-do-f) | 3 | 570 đ | Thay F1 nếu đứt |
| [ ] | Gạch men hoặc đĩa sứ | 1 | Có sẵn ở nhà | Kê điện trở nóng |

Cộng: 60.306 đ. Cả hai bảng 1.1 và 1.2: 167.010 đ, tính cả dự phòng là 200.184 đ, chưa gồm phí giao hàng.

### 1.3. Mạch và đồ dùng của nhóm

| Có | Món | Số lượng | Dùng để |
| --- | --- | --- | --- |
| [ ] | PCB trần | 1, nên có 2 | Mẫu thử và dự phòng |
| [ ] | Linh kiện theo [danh sách mua](../hardware/dc-power-protection-system/bom/shopping_list.csv), chia túi theo mục 2.1 | 1 bộ, có dự phòng | Hàn board |
| [ ] | Blue Pill cho board, **đã hàn chân và nạp firmware** | 1, nên có 2 | Vi điều khiển |
| [ ] | OLED đã hàn chân | 1 | Màn hình |
| [ ] | Blue Pill dư, đã nạp [chương trình phát xung](load_pulse/README.md), có dán nhãn | 1 | Kích module MOSFET |
| [ ] | Củ sạc USB 5 V và cáp đúng cổng | 1 bộ | Nuôi Blue Pill dư |
| [ ] | ST-Link | 1 | Nạp firmware sau hiệu chuẩn |
| [ ] | Mạch USB-UART mức 3,3 V | 1 | Đọc log, chạy [script hiệu chuẩn](calibration/calibrate.py) |
| [ ] | Laptop và sạc | 1 | Nạp, ghi log, lưu dữ liệu |
| [ ] | USB lưu trữ, mượn được là đủ | 1 | Chép ảnh và CSV từ máy hiện sóng. Không có thì nối máy hiện sóng với laptop bằng cáp USB, hoặc bật con trỏ đo rồi chụp màn hình bằng điện thoại |
| [ ] | Tua vít dẹt nhỏ | 1 | Chỉnh RV1, vặn domino |
| [ ] | Mỏ hàn chỉnh nhiệt, mũi nhỏ, và đế | 1, nên có 2 | Hàn board. Hỏi nơi đo có sẵn không |
| [ ] | Thiếc 0,5–0,6 mm, nhựa thông dạng gel, dây hút thiếc | 1 bộ | Hàn và gỡ cầu thiếc |
| [ ] | Nhíp đầu nhọn, kính lúp, cồn và bàn chải | 1 bộ | Gắp linh kiện, soi mối hàn, rửa board |
| [ ] | Kìm cắt, kìm tuốt dây, băng keo điện, giấy dán nhãn | 1 bộ | Cắt chân, làm dây, dán nhãn |

### 1.4. Thiết bị phải mượn

| Có | Thiết bị | Yêu cầu |
| --- | --- | --- |
| [ ] | Nguồn DC | Chỉnh được 0 đến ít nhất 16,5 V, cấp được trên 3 A, có giới hạn dòng |
| [ ] | Máy hiện sóng | 2 kênh là đủ, kèm 2 đầu dò; lưu được ảnh và CSV ra USB |
| [ ] | Đồng hồ đo áp | Tốt hơn hẳn 0,33% ở 15 V; loại ±0,5% không đủ để hiệu chuẩn |
| [ ] | Đồng hồ đo dòng | Thang đo được 2 A. Phải là cái thứ hai, để đo áp và dòng cùng lúc |

Nếu nơi cho mượn có tải điện tử thì mượn thêm cho các phép đo dòng ổn định. Vẫn cần điện trở và module MOSFET để đo thời gian ngắt.

## 2. Làm trước ở nhà

Làm xong cả mục này thì phiên đo chỉ còn đổi dây, vặn nguồn và bấm lưu.

### 2.1. Chia túi linh kiện

Board có 129 linh kiện, trong đó 104 cái dán bề mặt. Phần mất giờ nhất lúc hàn là đi tìm linh kiện, nên chia sẵn ở nhà thành ba túi theo mục 4, phần P. Trong mỗi túi, mỗi giá trị để trong một ngăn nhỏ có ghi **mã linh kiện và giá trị**.

Các món nhìn giống nhau, phải dán nhãn riêng:

| Dễ nhầm | Phân biệt |
| --- | --- |
| D2, D3 (1N4742A), D5 (1N4744A), D17 (1N4733A) | Cùng vỏ thủy tinh hoặc nhựa đen, đọc chữ trên thân bằng kính lúp |
| Q1, Q2 (AO4435) và U1 (LM393), U2 (TL431) | Cùng vỏ SOIC-8 |
| U3 (TPS54202) và U4 (MT3608) | Cùng vỏ SOT-23-6 |
| Q7, Q9 (AO3400A) và D6, D7, D8, D11, D12, D13, D18 (BAS70) | Đều là vỏ 3 chân rất nhỏ |
| Tụ không in giá trị | Chỉ lấy ra khỏi băng khi hàn |

Mở [sơ đồ linh kiện tương tác](../hardware/dc-power-protection-system/bom/ibom_dc-power-protection-system.html) trên laptop: bấm vào mã linh kiện thì vị trí và chiều trên board sáng lên.

### 2.2. Lắp bộ tải lên cầu đấu

![Sơ đồ đấu bộ tải](img/wiring.png)

1. Dán số 1 đến 12 lên cầu đấu, từ trái sang phải. Vít trên và vít dưới cùng số thông nhau. Mỗi vít kẹp tối đa 2 dây.
2. Hàn domino 3 chân và hàng chân 2 chân vào module D4184.
3. Đấu các dây cố định bằng dây 0,75 mm²:

| Nối | Từ | Tới |
| --- | --- | --- |
| Dây đỏ | Cọc 1 | Cọc 2 |
| Điện trở 220 Ω | Cọc 1 | Cọc 3 |
| Điện trở 20 Ω | Cọc 1 | Cọc 4 |
| Điện trở 5 Ω thứ nhất | Cọc 2 | Cọc 5 |
| Điện trở 5 Ω thứ hai | Cọc 5 | Cọc 6 |
| Module, chân `+` | Cọc 2 | Module |
| Module, chân `LOAD` | Cọc 7 | Module |
| Module, chân `−` | Cọc 8 | Module |
| Điện trở 0,1 Ω | Cọc 8 | Cọc 9 |
| Dây đỏ, đầu kia để trống, dán nhãn "J2+" | Cọc 1 | J2 cực + |
| Dây đen, đầu kia để trống, dán nhãn "J2−" | Cọc 9 | J2 cực − |
| Dây đỏ, đầu kia để trống, dán nhãn "NGUỒN+" | Cọc 10 | Cọc dương của nguồn |
| Dây đỏ, đầu kia để trống, dán nhãn "J1+" | Cọc 11 | J1 cực + |
| Dây đen rời, dán nhãn "J1−" | Cọc âm của nguồn | J1 cực − |

4. Làm hai dây rời, mỗi dây khoảng 10 cm, tuốt hai đầu: **dây S** (chọn tải) và **dây B** (nối cọc 10 với cọc 11).
5. Cắt đầu cắm của quạt, tuốt dây, đánh dấu dây dương.
6. Kê các điện trở 5 Ω, 20 Ω và 0,1 Ω lên gạch men, không để chạm nhau.
7. Dùng đồng hồ đo điện trở giữa các cọc, khi chưa nối board và chưa gắn dây S:

| Đo giữa | Phải được khoảng |
| --- | --- |
| Cọc 1 và 3 | 220 Ω |
| Cọc 1 và 4 | 20 Ω |
| Cọc 1 và 5 | 5 Ω |
| Cọc 1 và 6 | 10 Ω |
| Cọc 8 và 9 | Gần 0 Ω |

Trong quy trình, "dây S 5→7" nghĩa là gắn một đầu dây S vào cọc 5, đầu kia vào cọc 7:

| Dây S | Tải | Ai đóng tải |
| --- | --- | --- |
| 3→8, 4→8, 6→8 | 220 Ω, 20 Ω, 10 Ω | Đóng sẵn, có điện ngay khi board bật đầu ra |
| 5→7 | 5 Ω | Module, chỉ đóng khi nhấn RESET trên Blue Pill dư |

> Không bao giờ nối dây S 5→8. Tải 5 Ω đóng liên tục là quá dòng.

### 2.3. Laptop

1. Cắm USB-UART, mở Device Manager xem số cổng COM. Trong tài liệu này viết `COM5`, thay bằng số thật.
2. Nạp firmware bản Release vào Blue Pill của board, lúc này nó còn rời nên lấy điện từ chân 3,3 V của ST-Link. Nạp chương trình phát xung vào Blue Pill dư. **Dán nhãn hai con ngay**, nhìn chúng giống hệt nhau.
3. Thử Blue Pill của board khi còn rời: nối `PB12` với `GND`, cắm OLED (`GND`, `3V3`, `SCL` vào `PB6`, `SDA` vào `PB7`), cấp điện. OLED phải sáng và sau vài giây báo `FAULT`, vì chưa có mạch nguồn. Như vậy là chip, firmware và OLED đều tốt.
4. Vẫn với Blue Pill rời, nối `A9` vào chân `RX` của USB-UART, chung `GND`, rồi chạy thử lệnh ở mục 3.3. Phải thấy log hiện ra. Chạy thử cả hai lệnh ở mục 3.4. Cài `pyserial` bằng `python -m pip install pyserial` nếu báo thiếu.
5. Mở [bảng ghi kết quả](results/session-1/ket-qua.csv) bằng Excel và lưu thử, vẫn giữ định dạng CSV.
6. Để sẵn sạc laptop, tắt chế độ ngủ.

Hiệu chuẩn gắn với mã riêng của con Blue Pill. Sau bước B không được đổi sang con khác, nếu đổi phải hiệu chuẩn lại.

### 2.4. Diễn tập

Chưa có board vẫn tập được hai việc:

- Bộ tải: với adapter 12 V, nối cực + vào cọc 1, cực − vào cọc 9, dây S **6→7**, dây xung ở `PB1`. Nhấn RESET trên Blue Pill dư: tải có điện khoảng 2 giây rồi tắt.
- Đọc mục 3 và mục 4 một lượt, mỗi người nắm phần của mình.

Hỏi trước nơi cho mượn:

- Được dùng chỗ trong bao lâu, và **có được hàn tại đó không**. Nếu được, xin tới hàn trước một buổi.
- Có mỏ hàn, kính lúp, máy khò không.
- Model máy hiện sóng, số kênh, số đầu dò, cách lưu file.
- Dòng tối đa của nguồn, cọc âm của nguồn có nối đất hay không.

## 3. Thao tác dùng lặp lại

Mọi lệnh đều chạy ở thư mục gốc của repo.

Phân công: **người A** đấu dây, vặn nguồn, bấm nút. **Người B** chỉnh máy hiện sóng, đặt tên file, điền bảng. Nếu đi một mình thì làm cùng thứ tự, thời gian dài hơn.

### 3.1. Thao tác trên board

| Cần làm | Bấm |
| --- | --- |
| Bật hoặc tắt tải | Nhấn `ON/OFF` (SW1) một lần |
| Xóa lỗi | Giữ `MENU/OK` (SW2) hơn 1 giây tới khi OLED báo `RECOVERED, OUT OFF`. Tải vẫn tắt, phải nhấn `ON/OFF` để bật lại |
| **Đưa cấu hình về mặc định** | Tắt tải, nhấn nút RESET trên Blue Pill của **board**. Luôn về profile RESISTIVE |
| Vào menu | Nhấn ngắn `MENU/OK` |
| Chọn dòng | `UP`, `DOWN` |
| Sửa giá trị | Nhấn `MENU/OK` vào sửa, `UP` tăng, `DOWN` giảm (giữ để chạy nhanh), nhấn `MENU/OK` để xong |
| Áp dụng | Đi xuống dòng `Apply`, nhấn `MENU/OK`. Dòng đầu phải hiện `CONFIG APPLIED` |
| Thoát menu | Giữ `MENU/OK` hơn 1 giây |

Chỉ áp dụng được cấu hình khi tải đang tắt. Đổi profile: vào dòng `Profile`, nhấn `MENU/OK`, nhấn `UP` tới tên cần dùng, nhấn `MENU/OK`, rồi `Apply`.

Trên OLED, dòng `W` là cảnh báo, dòng `F` là nguyên nhân ngắt:

| Mã | Nghĩa |
| --- | --- |
| `UVL`, `UVT` | Áp vào thấp: chạm ngưỡng ngắt, hoặc ở vùng cảnh báo quá lâu |
| `OVL`, `OVT` | Áp vào cao: tương tự |
| `OCL`, `OCT` | Dòng cao, phần mềm ngắt: tương tự |
| `HWOCP` | Dòng cao, phần cứng ngắt |
| `VDR` | Sụt áp trên board quá lớn |
| `PWR`, `DATA`, `INIT` | Nguồn nội bộ, dữ liệu đo, hoặc khởi động có vấn đề |

### 3.2. Chụp một dạng sóng

1. Đặt các kênh và trigger theo bảng của bước đó.
2. Bấm **SINGLE**, chờ máy báo Ready hoặc Armed.
3. Làm thao tác kích.
4. So với dòng "Hợp lệ khi". Không hợp lệ thì làm lại, không lưu.
5. Lưu **ảnh PNG và CSV**, tên đúng như mã ghi trong test, ví dụ `T5a-1`, `T5a-2`, `T5a-3`. Máy không cho đặt tên thì ghi tên file của máy vào cột `file`.
6. Chụp thêm màn hình máy bằng điện thoại ở lượt 1.
7. Xóa lỗi trên board nếu bước đó làm ngắt, rồi sang lượt sau.

Quy tắc đầu dò:

- **Mọi kẹp mass đều kẹp vào cọc 9.** Không kẹp mass vào chỗ nào khác, vì kẹp mass của các kênh nối chung với nhau và với đất của máy.
- CH1 luôn đo dòng: đầu dò ở **cọc 8, để X1**. CH2 để **X10**. Chỉnh hệ số trên máy cho khớp với công tắc trên đầu dò.
- Kênh đo dòng: 100 mV là khoảng 1 A.
- Cả hai kênh để DC, tắt giới hạn băng thông.

### 3.3. Ghi log UART

Dây: `GND` của USB-UART vào chân `GND` của J4, chân `RX` của USB-UART vào chân `TX` của J4. **Không nối** chân `TX` và chân nguồn của USB-UART.

```powershell
python verification/uart_log.py COM5 verification/results/session-1/uart.txt
```

Để chạy suốt phiên. Chỉ nhấn Ctrl+C khi cần chạy script hiệu chuẩn, xong thì mở lại, log được ghi nối tiếp.

### 3.4. Build và nạp lại firmware của board

Board bật nguồn 12 V, tải tắt. Từ ST-Link chỉ nối ba dây `SWDIO`, `SWCLK`, `GND`, **không nối 3,3 V**.

```powershell
cmake --build firmware/build/Release
```

```powershell
STM32_Programmer_CLI -c port=SWD -w firmware/build/Release/firmware.elf -v -rst
```

Nạp xong rút ST-Link ra.

### 3.5. Ghi kết quả

- Số đo điền vào cột `so_do` của [ket-qua.csv](results/session-1/ket-qua.csv), đúng dòng có mã ghi trong test. Điền số với dấu chấm thập phân, đơn vị đã ghi sẵn.
- File máy hiện sóng chép vào `verification/results/session-1/raw/`.
- Ảnh điện thoại chép vào `verification/results/session-1/photo/`.
- Có gì bất thường thì ghi vào cột `ghi_chu`. Không phân tích tại chỗ.

### 3.6. An toàn

- Đổi dây khi đã **tắt tải và tắt ngõ ra của nguồn**.
- Nguồn không vượt quá **16,5 V**, mọi lúc.
- Tắt nguồn ngay nếu có mùi khét, khói, hoặc nguồn bất ngờ chuyển sang giới hạn dòng (đèn CC).
- Không chạm điện trở sau khi chạy. Nóng có thể gây bỏng.
- Đồng hồ đo dòng: que đỏ ở lỗ 10 A, chỉ mắc nối tiếp. Đo xong chuyển que về lỗ đo áp ngay.
- Blue Pill dư lấy điện từ củ sạc USB, không nối GND của nó với board.

## 4. Quy trình hàn và đo

Thời gian là ước lượng cho hai người, chưa kiểm chứng. Phần P phụ thuộc tay nghề nhiều nhất.

| Phần | Nội dung | Phút | Cần máy hiện sóng |
| --- | --- | --- | --- |
| **P** | **Hàn và thử từng khối** | **240** | Không |
| M | Đấu tải, chỉnh ngưỡng quá áp, **hiệu chuẩn** | 55 | Không |
| 1, 2 | Nguồn nội bộ, sai số đo | 20 | Không |
| 3 | Sụt áp | 10 | Một lần |
| 4 | Ngắt theo điện áp vào | 15 | Không |
| 5 | Ngắt quá dòng bằng phần mềm | 20 | Có |
| 6 | Ngắt quá dòng bằng phần cứng | 30 | Có |
| 7, 8 | Phục hồi, tải thật | 20 | Một phần |
| — | Sao lưu, trả đồ | 10 | Không |

Hàn khoảng 4 giờ, đo khoảng 3 giờ, chưa tính nghỉ và sửa lỗi.

> **Nên tách thành hai buổi:** buổi đầu chỉ hàn, làm hết phần P, cần mỏ hàn, đồng hồ và nguồn chỉnh được có giới hạn dòng. Buổi sau mới mượn máy hiện sóng và làm từ phần M. Nếu bắt buộc làm trong một ngày, xem mục 5.

### Phần P. Hàn và thử từng khối

Nguyên tắc: hàn xong khối nào, cấp điện thử khối đó. **Chưa cắm Blue Pill và OLED cho tới P4**, để lỗi ở mạch nguồn không làm hỏng chúng.

Với mọi túi: hàn linh kiện dán trước, linh kiện xuyên lỗ sau. Trước khi cấp điện, rửa nhựa thông, soi từng IC bằng kính lúp tìm cầu thiếc, và đo nguội.

Chiều linh kiện cần nhìn kỹ: IC theo dấu chấm chân 1, diode theo vạch ở cực K, terminal block quay miệng ra mép board. D1, D15, D19 (SMBJ15CA) là loại hai chiều, gắn chiều nào cũng được.

**P1. Túi 1: đầu vào và ngắt quá áp.** 24 linh kiện.

- Dán: Q1, Q2, U1, U2, D1, D19, R1, R2, R3, R4, R5, R7, R8, R19, C1, C22, C23.
- Xuyên lỗ: D2, D3, R6, R9, RV1, kẹp cầu chì F1 và cầu chì, J1.
- Hàn luôn chân vào điểm đo `V_PROT` và `GND` cạnh đó.

Thử:

1. Đồng hồ thông mạch: J1+ với J1−, và `V_PROT` với `GND`, không được kêu liên tục.
2. Nguồn 5,0 V, giới hạn **0,1 A**, nối vào J1 (cực + phía trên). Dòng phải dưới 20 mA.
3. Đo `V_PROT` so với `GND`: phải gần bằng áp của nguồn, thấp hơn không quá 0,1 V. Ghi `P1-5`.
4. Nguồn 12,0 V, đo lại. Ghi `P1-12`.
5. Vặn lên từ từ, không quá 16,5 V. `V_PROT` phải **sụt hẳn xuống** ở đâu đó trong khoảng 14,8–16,5 V. Nếu số giảm chậm chạp, chạm điện trở 220 Ω giữa `V_PROT` và `GND` để xả. Ghi áp nguồn lúc đó vào `P1-ovp`. Chưa cần chỉnh RV1.

- **Nguồn báo CC:** tắt ngay. Kiểm tra chiều Q1, Q2 và cầu thiếc.
- **`V_PROT` bằng 0 ở 5 V và 12 V:** kiểm tra cầu chì, chiều U1, U2, giá trị R4, R5, R7.
- **`V_PROT` không sụt ở 16,5 V:** vặn nguồn xuống, kiểm tra U1, R3, R2. Không đi tiếp khi chưa sửa xong.

**P2. Túi 2: nguồn điều khiển.** 17 linh kiện. Tắt và tháo nguồn khi hàn.

- Dán: U3, U4, L1, L2, D4, D20, R10, R11, R12, C2, C3, C4, C5, C6, C7, C8.
- Xuyên lỗ: R13.
- Hàn chân vào `4V`, `5V` và `GND` ở hàng điểm đo bên trái.

Thử: đo nguội `4V` và `5V` với `GND`, rồi nguồn 12,0 V, giới hạn **0,2 A**.

| Điểm đo | Phải được | Ghi |
| --- | --- | --- |
| `4V` | 3,7–4,1 V | `P2-4V` |
| `5V` | 4,75–5,25 V | `P2-5V` |

- **`5V` cao hơn 5,25 V:** tắt ngay, kiểm tra R12 (22k) và R13 (3k). Cắm Blue Pill vào lúc này có thể hỏng nó.
- **`4V` bằng 0:** kiểm tra U3, L1, C4. **`4V` đúng mà `5V` chỉ khoảng 3,5–3,8 V:** U4 chưa chạy, kiểm tra U4, L2, D4.

**P3. Túi 3: phần còn lại.** Tắt và tháo nguồn khi hàn. Hàn theo từng vùng có chữ trên board:

| Vùng | Dán | Xuyên lỗ |
| --- | --- | --- |
| Đo lường | U6, R14, R15, R16, R31–R37, R39, R40, D6, D7, D8, D11, D12, D13, C9, C12, C13 | D9, D10 |
| Logic bảo vệ | U7, R17, R18, R20, R21, C11, C20, C21 | — |
| Giám sát nguồn | U10, Q9, D18, R53, R55, R56, R59, R60, R61, R63, C17, C18, C24, C25 | D17, R54, R57, R58 |
| Công tắc tải | Q3, Q4, Q7, D15, D16, D21, R22, R23, R25, R27–R30, R47, R62 | Q5, Q6, D5, D14, R24, R26, C19, J2 |
| Vi điều khiển | SW1–SW4, R38, R41–R46, C14 | Đế cắm A1, J3, J4 |

Hàn chân vào các điểm đo còn lại: `3V3`, `PG`, `EN`, `I_SENSE` và `SHDN`. `SHDN` (TP11) không có chữ trên board, xem hình. Chân nhô lên khoảng 8 mm để móc được đầu dò.

![Vị trí điểm đo trên board](img/board.png)

Thử, **vẫn chưa cắm Blue Pill và OLED**:

1. Đo nguội: J1+, J2+, `V_PROT`, `5V`, `3V3` với `GND`, que đỏ ở điểm đo. Không điểm nào được kêu liên tục.
2. Nguồn 12,0 V, giới hạn 0,2 A.

| Điểm đo | Phải được | Ghi |
| --- | --- | --- |
| `5V` | 4,75–5,25 V | `P3-5V` |
| `PG` | 3,0–5,5 V | `P3-PG` |
| J2+ so với J2− | Dưới 0,5 V (tải đang tắt) | `P3-J2` |

- **`PG` gần 0 V:** một kênh giám sát đang báo hỏng. Kiểm tra U10, R53, R54, R56, R57.
- **J2 có 12 V:** công tắc tải bị thông. Kiểm tra Q3, Q4, Q5, Q6, R24.

**P4. Cắm Blue Pill và OLED.**

1. **Tắt nguồn.** Cắm Blue Pill đã dán nhãn cho board: **cổng USB quay ra mép trái** (phía D20), hàng chân SWD quay về phía nút `ON/OFF`. Cắm ngược có thể hỏng Blue Pill.
2. Cắm OLED vào J3, đối chiếu chữ `GND`, `3V3`, `SCL`, `SDA` trên board với chữ trên OLED. Có loại OLED đổi chỗ hai chân đầu.
3. Không cắm cáp USB và ST-Link. Nguồn 12,0 V, giới hạn **0,3 A**. Bật nguồn.
4. Đo `3V3`: phải 3,20–3,40 V. Ghi `P4-3V3`.
5. OLED phải hiện `READY`. Ghi `P4-oled`. Nếu hiện `HWOCP`, giữ `MENU/OK` hơn 1 giây một lần. Hiện lại thì xem U7, U1, R20, R21.
6. Nối USB-UART và chạy log theo mục 3.3. Phải thấy dòng `meas` mỗi giây, với `vin` khoảng 12000.

**P5. Thử nhanh các chức năng.** Nối bộ tải theo bước M1, dây S **4→8**, giới hạn 1,5 A, nguồn 12,0 V.

1. Nhấn `ON/OFF`: OLED báo `OUTPUT ON`, J2 có khoảng 12 V, `Iload` khoảng 0,6 A. Ghi `P5-on`.
2. Nhấn `ON/OFF` lần nữa: tải tắt. Ghi `P5-off`.
3. Nhấn ngắn `MENU/OK`, thử `UP`, `DOWN`, rồi giữ `MENU/OK` để thoát.
4. Sờ gần (không chạm) các IC nguồn: không được có mùi khét hay nóng rát.
5. Chụp hai mặt board, lưu `photo/board-truoc.jpg`, `photo/board-sau.jpg`.

Tới đây board đã sẵn sàng để đo. Nếu tách hai buổi thì dừng ở đây.

### Phần M. Chuẩn bị đo

Phần này chưa phải test. Nó đưa board về trạng thái đúng để các test sau có ý nghĩa.

**M1. Đấu dây ban đầu.** Nguồn đang tắt. Phần nào đã nối ở P5 thì kiểm tra lại.

1. Nối năm dây đã dán nhãn: NGUỒN+, J1+, J1−, J2+ và J2−. Trên J1, cực + ở phía trên. Trên J2, cực + ở **phía dưới**.
2. Gắn dây B 10→11. Không gắn dây S.
3. Nối USB-UART và chạy log theo mục 3.3.
4. Chụp ảnh toàn bộ bàn đo, lưu `photo/ban-do.jpg`.
5. Ghi model nguồn, máy hiện sóng, hai đồng hồ vào các dòng `M1-nguon`, `M1-scope`, `M1-dmm1`, `M1-dmm2`. Ghi mã commit vào `M1-commit`, lấy bằng lệnh:

```powershell
git rev-parse --short HEAD
```

**M2. Đo nguội.** Rút dây J1+ và J2+ khỏi board. Đồng hồ ở thang thông mạch, que đỏ ở điểm đo, que đen ở `GND`. Đo J1+, J2+, `V_PROT`, `5V`, `3V3`.

- Ghi `ok` vào `M2`.
- **Hợp lệ khi:** không điểm nào kêu liên tục (kêu một thoáng do tụ nạp là bình thường).
- **Nếu kêu:** dừng, tìm chỗ chập. Không cấp nguồn.
- Nối lại J1+ và J2+.

**M3. Chỉnh ngưỡng quá áp bằng RV1.** Đồng hồ đo áp đặt thẳng lên hai vít J1.

1. Nguồn 14,0 V, giới hạn 0,5 A, tải tắt.
2. Vặn nguồn lên thật chậm, mỗi lần khoảng 0,05 V. OLED báo `FAULT`, `OVL` trước đó là bình thường, vặn tiếp.
3. Tới khi **OLED tắt hẳn** thì dừng, đọc đồng hồ. Đó là ngưỡng OVP. Tới 16,5 V mà chưa tắt thì cũng dừng.
4. Vặn nguồn về 14 V cho OLED sáng lại.
5. Ngưỡng chưa nằm trong **15,9–16,1 V** thì xoay RV1 **5 vòng** theo một chiều rồi làm lại từ bước 2. Nếu ngưỡng đi xa hơn 16,0 V thì xoay chiều ngược lại. Mỗi vòng đổi khoảng 0,03 V; vít có khoảng 25 vòng.
6. Khi đã đạt, đo ngưỡng **3 lần** không chạm RV1. Ghi `M3-1`, `M3-2`, `M3-3`.
7. Từ trạng thái OLED tắt, hạ nguồn chậm tới khi OLED sáng lại, ghi `M3-ve`.

- **Nếu hết vòng mà chưa tới 15,9 V:** chấp nhận được từ 15,75 V, ghi chú lại. Thấp hơn thì phần mềm không kịp ngắt trước ở 15,6 V.
- **Nếu ngưỡng cao hơn 16,4 V:** phải hạ xuống, vì D1 và D19 bắt đầu dẫn từ 16,7 V.

Hiệu chuẩn là bước bắt buộc: chưa hiệu chuẩn thì số đo áp có thể lệch tới vài phần trăm, và mọi ngưỡng ngắt lệch theo.

**M4. Chạy script hiệu chuẩn.**

1. Dây S **3→8**. Nguồn **6,0 V**, giới hạn **1,5 A**, bật nguồn.
2. Dừng log UART bằng Ctrl+C, rồi chạy:

```powershell
python verification/calibration/calibrate.py COM5 board1
```

3. Script bảo nhấn RESET: nhấn RESET trên Blue Pill của board.
4. Vào menu chọn profile **ELECTRONIC**, `Apply`, giữ `MENU/OK` để thoát, nhấn `ON/OFF` để bật tải.
5. Làm theo script. Nơi đặt que đo:

| Script hỏi | Que đỏ | Que đen |
| --- | --- | --- |
| Chân 3,3 V | `3V3` | `GND` |
| Cọc nguồn vào (J1) | Vít J1 + | Vít J1 − |
| Cọc ra tải (J2) | Vít J2 + | Vít J2 − |

6. Script chuyển sang đo dòng: nhấn `ON/OFF` tắt tải, tắt nguồn, **tháo dây S**. Mắc đồng hồ đo dòng thay chỗ dây S, que đen ở cọc 8, que đỏ theo bảng:

| Điểm | Que đỏ | Vặn nguồn tới khi đồng hồ chỉ |
| --- | --- | --- |
| 0,25 A | Cọc 4 | 0,25–0,28 A (nguồn khoảng 5,5 V) |
| 0,8 A | Cọc 6 | 0,78–0,82 A (nguồn khoảng 8,3 V) |

Giữa hai điểm phải tắt tải rồi mới chuyển que. Nếu đã tắt nguồn thì cấu hình về RESISTIVE, nên chọn lại ELECTRONIC trước khi bật tải.

- **Hợp lệ khi:** script in ra một dòng bắt đầu bằng `{ {`.
- **Nếu script báo vượt dung sai:** đo lại đúng điểm, đừng sửa số.

**M5. Nạp giá trị hiệu chuẩn.**

1. Mở [board_cal.c](../firmware/src/platform/board_cal.c), dán dòng đó vào bảng `boards[]`, ngay trên dòng `};`.
2. Nguồn 12 V, tải tắt, build và nạp theo mục 3.4. Rút ST-Link.

### Test 1. Nguồn nội bộ

- **Thử gì:** hai đường nguồn 5 V và 3,3 V nuôi mạch, và công suất mạch tự ăn khi không có tải.
- **Vì sao:** nguồn nội bộ sai thì vi điều khiển và mạch đo đều sai theo.
- **Đạt khi:** `5V` trong 4,75–5,25 V, `3V3` trong 3,201–3,399 V, công suất không quá 2 W, ở cả ba mức nguồn vào.

Làm:

1. Tắt nguồn. Không gắn dây S. Tháo dây B, mắc đồng hồ đo dòng vào chỗ đó: que đỏ cọc 10, que đen cọc 11. Giới hạn dòng của nguồn 0,5 A.
2. Bật nguồn, vặn cho đồng hồ đo áp tại hai vít J1 chỉ đúng mức trong bảng. Chờ 5 giây.
3. Đo `5V` và `3V3`, que đen ở `GND`. Ghi dòng vào khi tải tắt, rồi nhấn `ON/OFF` và ghi dòng vào khi bật.

| Nguồn tại J1 | `5V` | `3V3` | Dòng, tải tắt | Dòng, tải bật | Dòng tối đa cho 2 W |
| --- | --- | --- | --- | --- | --- |
| 5,0 V | `T1-5-5V` | `T1-5-3V3` | `T1-5-off` | `T1-5-on` | 0,400 A |
| 10,0 V | `T1-10-5V` | `T1-10-3V3` | `T1-10-off` | `T1-10-on` | 0,200 A |
| 15,0 V | `T1-15-5V` | `T1-15-3V3` | `T1-15-off` | `T1-15-on` | 0,133 A |

4. Tắt nguồn, gắn lại dây B.

### Test 2. Sai số đo

- **Thử gì:** so số board đo được với đồng hồ, ở các điểm **khác** điểm đã dùng để hiệu chuẩn.
- **Vì sao:** mọi quyết định ngắt của phần mềm đều dựa trên số đo này.
- **Đạt khi:** áp sai không quá 0,05 V, dòng không quá 0,05 A, sụt áp không quá 0,1 V. Script tự so và in kết quả.

Làm:

1. Dây S **3→8**, nguồn **5,0 V**, giới hạn 1,5 A, bật nguồn. Dừng log UART bằng Ctrl+C, rồi chạy:

```powershell
python verification/calibration/calibrate.py COM5 board1 --check
```

2. Làm theo script ở 5, 10, 15 V. Điểm 5 V phải chỉnh để đồng hồ tại J1 chỉ 5,00–5,05 V. Chỗ đặt que giống bước M4.
3. Điểm dòng: tắt tải, tháo dây S, đồng hồ đo dòng que đỏ cọc 4, que đen cọc 8, vặn nguồn tới khi đồng hồ chỉ 0,50 A (khoảng 10,3 V).
4. Script tự lưu bảng số liệu vào `verification/results/`. Ghi `dat` hoặc `khong dat` vào `T2`. Mở lại log UART.

- **Nếu không đạt:** kiểm tra chỗ đặt que, chạy lại một lần. Vẫn không đạt thì ghi lại và đi tiếp.

### Test 3. Sụt áp qua board

- **Thử gì:** áp bị mất giữa đầu vào J1 và đầu ra J2 khi có dòng chạy qua.
- **Vì sao:** board nằm nối tiếp giữa nguồn và tải, hao nhiều quá thì tải nhận thiếu áp.
- **Đạt khi:** quy về 1 A không quá 0,2 V, quy về 2 A không quá 0,4 V.

Làm:

1. Tắt tải. Đồng hồ đo dòng: que đỏ cọc 6, que đen cọc 8, không gắn dây S. Đồng hồ đo áp ở thang mV: que đỏ **vít J1 +**, que đen **vít J2 +**. Số đọc được chính là sụt áp.
2. Giới hạn dòng 1,5 A, nguồn 8 V, bật tải, vặn nguồn lên tới khi đồng hồ chỉ **0,90 A** (khoảng 9,3 V). Chờ 10 giây.
3. Ghi dòng vào `T3-I`, sụt áp vào `T3-dV`. Chụp OLED.
4. **Giữ nguyên, đo thêm cho test 5 và 6.** CH1 ở cọc 8, 20 mV/ô, 10 ms/ô, bật giới hạn băng thông 20 MHz, đo tự động Mean. Ghi vào `T3-U`, lưu ảnh `T3`. Xong tắt giới hạn băng thông.

Cách tính: điện trở đường công suất = `T3-dV` / `T3-I`; nhân với 1 A và 2 A để ra sụt áp. `T3-U` / `T3-I` cho biết 1 A ứng với bao nhiêu mV trên CH1. Điện trở 0,1 Ω sai số 5% nên phải có số này. **Không được bỏ.**

Đo ở 0,90 A vì phần mềm sẽ ngắt nếu dòng vượt 0,95 A quá lâu.

### Test 4. Ngắt theo điện áp vào

- **Thử gì:** vặn nguồn xuống quá thấp và lên quá cao khi tải đang chạy.
- **Vì sao:** tải dùng sai áp có thể hỏng hoặc chạy sai.
- **Đạt khi:** board báo đúng loại lỗi, tải tắt, và ngắt đúng ngưỡng với sai lệch không quá 0,05 V.

Phần mềm có hai mức. Vào **vùng cảnh báo** (dưới 4,8 V hoặc trên 15,2 V) thì cho chạy thêm một lúc rồi mới ngắt. Chạm **ngưỡng ngắt** (4,6 V hoặc 15,6 V) thì ngắt ngay.

Làm: dây S **4→8**, giới hạn 1,5 A, đồng hồ đo áp ở hai vít J1.

| Mã | Cấu hình | Bắt đầu | Vặn | Áp lúc ngắt | OLED |
| --- | --- | --- | --- | --- | --- |
| `T4a` | Nhấn RESET trên board | 6,0 V | Xuống thật chậm | Khoảng 4,8 V | `UVT` |
| `T4b` | `UV time` chỉnh lên 10000 ms | 6,0 V | Xuống, qua 4,8 V rồi thì vặn tới 4,6 V trong vài giây | Khoảng 4,6 V | `WARNING`, rồi `UVL` |
| `T4c` | Nhấn RESET trên board | 14,5 V | Lên thật chậm | Khoảng 15,2 V | `OVT` |
| `T4d` | `OV time` chỉnh lên 10000 ms | 14,5 V | Lên, qua 15,2 V rồi thì vặn tới 15,6 V trong vài giây | Khoảng 15,6 V | `WARNING`, rồi `OVL` |

1. Tắt tải, đặt cấu hình theo bảng (mục 3.1), đặt nguồn ở mức bắt đầu, bật tải.
2. Vặn nguồn mỗi lần khoảng 0,05 V, mắt nhìn đồng hồ. Tới khi OLED báo `FAULT` thì dừng.
3. Ghi áp trên đồng hồ vào dòng cùng mã, mã lỗi vào dòng `-oled`. Chụp OLED.
4. Vặn nguồn về mức bắt đầu, giữ `MENU/OK` để xóa lỗi.

Không vặn quá 15,8 V trong test này.

### Test 5. Ngắt quá dòng bằng phần mềm

- **Thử gì:** đóng tải quá dòng đột ngột rồi đo xem bao lâu thì tải bị cắt.
- **Vì sao:** đây là lớp bảo vệ có thể chỉnh được, dùng cho quá tải vừa phải.
- **Đạt khi:** vượt ngưỡng ngắt thì cắt trong **10 ms**; chỉ vượt ngưỡng cảnh báo thì cắt sau đúng thời gian cho phép 100 ms, cộng không quá 10 ms.

Chuẩn bị: tắt tải, tháo đồng hồ đo dòng, gắn dây S **5→7**. Cấp điện Blue Pill dư bằng củ sạc USB, nối `GND` của nó vào `GND` của module, dây xung vào `PWM`. "**Phát xung**" là nhấn RESET trên **Blue Pill dư**; khoảng 1 giây sau tải mới đóng. Nhấn RESET trên board để về cấu hình mặc định.

| Kênh | Điểm đo | Thang |
| --- | --- | --- |
| CH1 | Cọc 8 (dòng, X1) | 50 mV/ô |
| CH2 | Cọc 1 (áp ra tải, X10) | 5 V/ô |

Trigger CH1 cạnh lên 50 mV, đặt ở ô thứ 2 từ trái. Giới hạn dòng của nguồn **3 A** hoặc mức cao nhất.

| Mã | Dây xung | Nguồn | Thời gian/ô | Dòng trên CH1 | Phải ngắt sau | OLED |
| --- | --- | --- | --- | --- | --- | --- |
| `T5a` | `PB0` | 9,8 V | 2 ms | 165–205 mV (khoảng 1,9 A) | Không quá 10 ms | `OCL` |
| `T5b` | `PB1` | 6,4 V | 20 ms | 105–140 mV (khoảng 1,2 A) | 100–110 ms | `OCT` |

Mỗi mã 3 lượt, mỗi lượt:

1. Xóa lỗi nếu có. Nhấn `ON/OFF`, OLED báo `RUNNING`.
2. Bấm SINGLE, rồi phát xung.
3. Con trỏ 1 ở lúc CH1 nhảy lên, con trỏ 2 ở lúc CH1 về 0. Ghi thời gian vào `T5a-1` … `T5b-3`, lưu file cùng tên.
4. Ghi mã lỗi trên OLED vào `T5a-oled`, `T5b-oled`.

- **Hợp lệ khi:** dòng nằm trong khoảng ở bảng.
- **Nếu `T5a` báo `HWOCP`, hoặc `T5b` báo `OCL`:** dòng hơi cao, hạ nguồn 0,3 V rồi làm lại.

### Test 6. Ngắt quá dòng bằng phần cứng

- **Thử gì:** tăng dòng tới khi mạch so sánh tự ngắt, không qua phần mềm. Tìm ngưỡng, rồi đo thời gian ngắt.
- **Vì sao:** khi gần ngắn mạch, phần mềm mất vài ms là quá chậm. Đây là lớp bảo vệ cuối cùng và là phần đáng trình bày nhất.
- **Đạt khi:** ngưỡng **trên 2 A và không quá 2,5 A**, thời gian ngắt **không quá 100 µs**.

Giữ nguyên cách đấu của test 5. Dây xung **`PB0`, tuyệt đối không dùng `PB1`**. Nhấn RESET trên board.

| Kênh | Điểm đo | Thang |
| --- | --- | --- |
| CH1 | Cọc 8 (dòng, X1) | 50 mV/ô |
| CH2 | `SHDN` (lệnh ngắt của phần cứng, X10) | 2 V/ô |

**T6a. Tìm ngưỡng.** Trigger CH1 cạnh lên 100 mV, 500 µs/ô.

1. Nguồn 10,5 V. Bật tải, SINGLE, phát xung, nhìn mã lỗi trên OLED.
2. `OCL` nghĩa là phần mềm ngắt, dòng chưa tới ngưỡng phần cứng: tăng nguồn **0,3 V**, xóa lỗi, làm lại. Không lưu các lượt dò này.
3. Gặp `HWOCP` thì lùi 0,3 V, rồi tăng từng **0,1 V** tới khi gặp lại.
4. Lưu hai lượt cuối: lượt `OCL` cuối cùng là `T6a-duoi-1`, lượt `HWOCP` đầu tiên là `T6a-tren-1`. Ghi áp phẳng của CH1 ở lượt dưới, áp đỉnh ở lượt trên, đơn vị mV.
5. Lặp lại bước dò 0,1 V thêm 2 lần, đuôi `-2`, `-3`.

- **Dự kiến:** ngưỡng ở 2,13–2,39 A, tức nguồn khoảng 11–12,5 V.
- **Dừng ở 13,2 V** nếu vẫn báo `OCL`: dòng đã quá 2,5 A. Ghi lại và bỏ T6b.

**T6b. Đo thời gian ngắt.** Trigger **CH2 cạnh lên 1,5 V** ở giữa màn hình, **20 µs/ô**, nguồn **14,0 V**.

1. Làm 3 lượt, lưu `T6b-1` đến `T6b-3`.
2. Con trỏ 1 ở lúc CH1 vượt mức mV của ngưỡng tìm được ở T6a. Con trỏ 2 ở lúc CH1 còn dưới 10% giá trị đỉnh. Ghi thời gian.

- **Hợp lệ khi:** thấy trọn đoạn dòng lên, `SHDN` lên, dòng về 0. Không thấy chỗ dòng lên thì đổi sang 50 µs/ô.

### Test 7. Giữ lỗi và phục hồi

- **Thử gì:** sau khi ngắt, thử mọi cách có thể làm tải lỡ bật lại: bấm nút, reset, mất điện.
- **Vì sao:** tải tự có điện lại khi sự cố chưa được xử lý là nguy hiểm.
- **Đạt khi:** tải chỉ có điện lại sau khi người dùng **xóa lỗi rồi bấm bật**.

Làm ngay sau lượt cuối của T6b, khi OLED đang báo `HWOCP`. Rút dây xung. Đồng hồ đo áp ở hai vít J2: tải tắt thì gần 0 V.

| Mã | Làm | Phải thấy |
| --- | --- | --- |
| `T7a` | Nhấn `ON/OFF` | `ON REJECTED: STATE`, tải tắt |
| `T7b` | Nhấn RESET trên board, chờ 5 giây | Vẫn `FAULT`, `HWOCP` |
| `T7c` | Tắt nguồn 10 giây, bật lại, chờ 5 giây | Vẫn `FAULT`, `HWOCP` |
| `T7d` | Giữ `MENU/OK` hơn 1 giây | `RECOVERED, OUT OFF`, tải vẫn tắt |
| `T7e` | Nhấn `ON/OFF` | `OUTPUT ON`, tải có điện |
| `T7f` | Tải đang bật, nhấn RESET trên board, chờ 5 giây | `READY`, tải tắt |
| `T7g` | Bật tải, tắt nguồn 5 giây, bật lại, chờ 5 giây | `READY`, tải tắt |

Ghi `dat` hoặc điều nhìn thấy vào dòng cùng mã. Quay một đoạn video bằng điện thoại, dùng được cho phần trình bày.

### Test 8. Tải thật

- **Thử gì:** bật ba loại tải với cấu hình tương ứng. Tụ và quạt hút dòng lớn lúc mới bật.
- **Vì sao:** bảo vệ tốt mà ngắt nhầm lúc khởi động thì không dùng được.
- **Đạt khi:** tải chạy ổn định, board báo `RUNNING`, không ngắt nhầm.

Nguồn **12,0 V**, giới hạn 3 A. CH1 ở cọc 8, 50 mV/ô; CH2 ở cọc 1, X10, 5 V/ô. Trigger CH2 cạnh lên 2 V, ở ô thứ 2 từ trái.

| Mã | Tải | Cấu hình | Thời gian/ô |
| --- | --- | --- | --- |
| `T8a` | Dây S 4→8 (20 Ω) | RESISTIVE | 2 ms |
| `T8b` | Dây S 4→8, thêm tụ 100 µF: chân **+** ở cọc 2, chân **−** ở cọc 8 | ELECTRONIC | 2 ms |
| `T8c` | Tháo dây S và tụ. Quạt: dây **+** ở cọc 2, dây **−** ở cọc 8 | FAN | 200 ms |

1. Tắt tải và nguồn, đấu tải. Bật nguồn, chọn cấu hình, `Apply`, thoát menu.
2. SINGLE, nhấn `ON/OFF`. Lưu file cùng mã.
3. Ghi đỉnh dòng (mV trên CH1) vào dòng cùng mã, trạng thái OLED sau 3 giây vào dòng `-oled`.

- **Kiểm tra cực tính của tụ hai lần trước khi bật.** Cắm ngược tụ có thể nổ. Trước khi tháo tụ, tắt tải và chờ 5 giây.
- Giữ quạt cho khỏi chạy, không để dây chạm cánh.

### Trước khi về

- [ ] Chép toàn bộ file từ máy hiện sóng vào `raw/`, mở thử ít nhất 3 file CSV. Chép ảnh và video vào `photo/`.
- [ ] Cột `so_do` không còn ô trống. Bước bỏ qua thì ghi `bo qua` và lý do.
- [ ] File `uart.txt` có dữ liệu tới cuối phiên.
- [ ] Dòng hiệu chuẩn đã nằm trong `board_cal.c`.
- [ ] Sao lưu cả thư mục `session-1` sang điện thoại hoặc máy thứ hai.
- [ ] Kiểm đủ đầu dò và dây của thiết bị mượn.

## 5. Nếu thiếu thời gian

| Còn lại sau phần P | Làm |
| --- | --- |
| Từ 3 giờ | Đủ 8 test |
| Khoảng 2 giờ | Phần M, test 2, 3, 5, 6, 7. Test 5 và 6 mỗi mã 2 lượt |
| Dưới 2 giờ | Chỉ làm phần M và test 2, rồi hẹn lại buổi khác. Đừng đo vội test 6 |

Nếu hỏng một bước quá 10 phút thì ghi chú, sang bước sau, cuối phiên quay lại. Nếu phần P kẹt quá 1 giờ ở một khối, gọi nơi cho mượn để dời phần đo.

Test 1, 4, 7 không cần máy hiện sóng, nên có thể làm bù sau nếu nhóm có nguồn chỉnh được.

## 6. Những gì phiên đo này không chứng minh

Ghi đúng các điểm này khi viết báo cáo, không ghi là "đạt":

| Yêu cầu | Phiên này có gì | Phần còn lại dựa vào |
| --- | --- | --- |
| PR-PERF-02, dòng liên tục 1 A | Chạy ngắn ở 0,90 A | Tính toán. Firmware chỉ cho `I warn` tối đa 0,95 A nên chưa giữ được đúng 1 A |
| PR-PERF-03, trên 1 A đến 2 A trong tối đa 1 s | Test 5 cho thấy dòng bị cắt đúng hạn | Chưa thử giữ 2 A gần 1 s |
| PR-PERF-05, `V_load` dưới 5 V | Đo từ 5 V trở lên | Chưa kiểm chứng |
| PR-PERF-06, sai số dòng 0–2 A | Hiệu chuẩn ở 0,25 và 0,8 A, kiểm tra ở 0,5 A | Chưa kiểm chứng trên 0,8 A |
| PR-PERF-08, cập nhật màn hình 200 ms | Không đo | Chu kỳ 100 ms đặt trong firmware |
| PR-PERF-11, ngắt phần mềm 10 ms | Đo trực tiếp với dòng | Với điện áp chỉ xác nhận ngắt đúng ngưỡng, chưa đo thời gian. Với sụt áp chỉ có test tự động trên máy tính |
| PR-PERF-12, 13, sụt áp ở 1 A và 2 A | Đo ở 0,90 A | Suy ra từ điện trở đường công suất |
| Ngược cực | Không thử | Tính toán và thiết kế |
| Ripple, dạng sóng khởi động, dòng rò | Không đo | Tính toán, mô phỏng nếu có; còn lại ghi chưa kiểm chứng |

Kích thước, khối lượng và chi phí đo ở nhà bằng thước, cân và hóa đơn.

## 7. Đối chiếu với Test Specification

| Test | Phép thử | Yêu cầu |
| --- | --- | --- |
| 1 | TS-HW-02, TS-IN-06 | PR-PWR-01, 04; PR-PERF-01 |
| 2 | TS-HW-04, 05 | PR-PERF-04 đến 07 |
| 3 | TS-IN-02 | PR-PERF-12, 13 |
| 4 | TS-SW-03, 04 | FR-08, 09, 10 |
| 5 | TS-IN-04 | PR-PERF-11 |
| 6 | TS-HW-09, TS-IN-03 | PR-PERF-09, 10 |
| 7 | TS-HW-08, TS-SW-07, 08 | FR-11; PR-PWR-02 |
| 8 | TS-IN-07 | UC-07 |

Mỗi test chỉ phủ một phần phép thử tương ứng, theo giới hạn ở mục 6.
