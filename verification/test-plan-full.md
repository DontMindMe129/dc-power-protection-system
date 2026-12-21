# Test plan đầy đủ, 29 bước đo

> Bản mở rộng, chỉ dùng khi còn dư thời gian. Bản dùng chính là [test-plan.md](test-plan.md), gồm 8 test cốt lõi.
>
> Bản này viết khi board chưa được hàn. Board đã hàn sẵn thì thay phần hàn bằng phần P của [test-plan.md](test-plan.md).

Kịch bản chạy các phép thử trong [Test Specification](../docs/test-specification.md) trong một phiên mượn máy hiện sóng và nguồn. Board được **hàn ngay tại chỗ** trước khi đo. Phiên đo chỉ thu dữ liệu, phân tích làm sau.

> Cách dùng: làm mục 1 và 2 trước ngày mượn. Trong phiên đo chỉ cần mở mục 4 và làm lần lượt từ trên xuống. Mục 3 là các thao tác lặp lại, đọc một lần trước khi đi.
>
> Quy trình này chưa chạy thử trên board thật. Các mức dòng, áp được tính từ giá trị linh kiện, nên mỗi bước đều có dòng "Hợp lệ khi" để biết số đo có dùng được không.

## 1. Đồ cần chuẩn bị

Giá và tồn kho tra trên Thegioiic ngày 2026-12-15, cần xem lại khi đặt.

### 1.1. Linh kiện cho bộ tải

| Có | Món | Cần | Dự phòng | Giá mỗi cái | Dùng để |
| --- | --- | --- | --- | --- | --- |
| [ ] | [Điện trở nhôm 5 Ω/50 W](https://www.thegioiic.com/dien-tro-vo-nhom-5-ohm-50w-5) | 2 | 1 | 18.240 đ | Tải 0,8 A đến 3 A |
| [ ] | [Điện trở nhôm 20 Ω/100 W](https://www.thegioiic.com/dien-tro-vo-nhom-20-ohm-100w-5) | 1 | 0 | 28.500 đ | Hiệu chuẩn 0,25 A; tải đi kèm tụ 100 µF |
| [ ] | [Module MOSFET D4184, có cách ly](https://www.thegioiic.com/d4184-mach-cong-suat-mosfet-40v-50a) | 1 | 1 | 12.540 đ | Đóng tải nhanh. Domino và hàng chân có thể phải tự hàn |
| [ ] | [Điện trở sứ 0,1 Ω/5 W](https://www.thegioiic.com/dien-tro-su-0-1-ohm-5w-5) | 1 | 1 | 1.710 đ | Đo dòng bằng máy hiện sóng. Sai số 5%, phải đo lại giá trị thật |
| [ ] | [Điện trở sứ 1 Ω/5 W](https://www.thegioiic.com/dien-tro-su-1-ohm-5w-5) | 1 | 1 | 1.710 đ | Tạm thay cầu chì F1 để tạo sụt áp |
| [ ] | [Điện trở sứ 220 Ω/5 W](https://www.thegioiic.com/dien-tro-su-220-ohm-5w-5) | 1 | 0 | 1.710 đ | Tải nhẹ dưới 0,1 A |
| [ ] | [Tụ hóa 100 µF/35 V](https://www.thegioiic.com/tu-hoa-100uf-35v-6-3x12mm-xuyen-lo) | 1 | 1 | 684 đ | Tải cho profile ELECTRONIC |
| [ ] | [Quạt 9225 12 V, tối đa 0,2 A](https://www.thegioiic.com/quat-sqgiun-9225-12vdc-92x92x25mm) | 1 | 0 | 25.080 đ | Tải cho profile FAN |

Cộng: 108.414 đ, tính cả dự phòng là 143.298 đ.

Tùy chọn: một thiết bị 12 V thật dưới 0,8 A (ví dụ router cũ) để có thêm dạng sóng khởi động.

### 1.2. Dây và phụ kiện

| Có | Món | Số lượng | Giá mỗi đơn vị | Dùng để |
| --- | --- | --- | --- | --- |
| [ ] | [Dây điện 0,75 mm² đỏ](https://www.thegioiic.com/day-dien-don-nhieu-loi-dong-rv-0-75-0-75mm2-mau-do) | 3 m | 7.524 đ | Đường dòng lớn, dây cực dương |
| [ ] | [Dây điện 0,75 mm² đen](https://www.thegioiic.com/day-dien-don-nhieu-loi-dong-rv-0-75-0-75mm2-mau-den) | 3 m | 7.524 đ | Đường dòng lớn, dây cực âm |
| [ ] | [Cầu đấu TB-1512, 12 cực 15 A](https://www.thegioiic.com/tb-1512-cau-dau-dien-terminal-khoi-tu-dien-12-cuc-15a-600v-co-day-0-5-1-5mm2) | 1 | 11.970 đ | Nối và đổi cách ghép điện trở, không dùng breadboard |
| [ ] | [Dây cắm cái–cái 20 cm](https://www.thegioiic.com/day-be-cai-cai-dai-20cm) | 10 sợi | 513 đ | UART, dây xung, ST-Link |
| [ ] | [Dây kẹp cá sấu 2 đầu, 50 cm](https://www.thegioiic.com/day-kep-ca-sau-2-dau-dai-50cm-mau-ngau-nhien) | 4 sợi | 2.850 đ | Chỉ để đo áp và tải nhẹ. Mạch dòng lớn và ampe kế dùng dây 0,75 mm² |
| [ ] | [Cầu chì ống F4A 5 × 20 mm](https://www.thegioiic.com/cau-chi-ong-thuy-tinh-4a-5x20mm-toc-do-f) | 3 | 570 đ | Thay F1 nếu đứt |
| [ ] | Gạch men hoặc đĩa sứ | 1 | Có sẵn ở nhà | Kê điện trở nóng |

Cộng: 75.354 đ. Cả hai bảng 1.1 và 1.2: 183.768 đ, tính cả dự phòng là 218.652 đ, chưa gồm phí giao hàng.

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
| [ ] | Máy hiện sóng | Nên có 4 kênh, kèm đủ đầu dò; lưu được ảnh và CSV ra USB |
| [ ] | Đồng hồ đo áp | Tốt hơn hẳn 0,33% ở 15 V; loại ±0,5% không đủ để hiệu chuẩn |
| [ ] | Đồng hồ đo dòng | Thang đo được 2 A. Phải là cái thứ hai, để đo áp và dòng cùng lúc |
| [ ] | Đồng hồ có đầu dò nhiệt (không bắt buộc) | Đo nhiệt khi chạy 1 A liên tục. Không có thì dán cảm biến NTC 10 kΩ lên linh kiện và đo điện trở bằng đồng hồ, hoặc bỏ phép đo nhiệt |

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
2. Hàn domino 3 chân và hàng chân 2 chân vào module D4184, nếu module chưa có sẵn. Hàn hai đoạn dây 0,75 mm², mỗi đoạn khoảng 15 cm, vào hai tai của từng điện trở nhôm, rồi quấn băng keo điện quanh tai. Điện trở sứ có sẵn chân dây, bắt thẳng vào vít.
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
| 5→7, 6→7 | 5 Ω, 10 Ω | Module, chỉ đóng khi nhấn RESET trên Blue Pill dư |

> Không bao giờ nối dây S 5→8. Tải 5 Ω đóng liên tục là quá dòng.

### 2.3. Laptop

1. Cắm USB-UART, mở Device Manager xem số cổng COM. Trong tài liệu này viết `COM5`, thay bằng số thật.
2. Nạp firmware bản Release vào Blue Pill của board, lúc này nó còn rời nên lấy điện từ chân 3,3 V của ST-Link. Nạp chương trình phát xung vào Blue Pill dư. **Dán nhãn hai con ngay**, nhìn chúng giống hệt nhau.
3. Thử Blue Pill của board khi còn rời: nối `PB12` với `GND`, cắm OLED (`GND`, `3V3`, `SCL` vào `PB6`, `SDA` vào `PB7`), cấp điện. OLED phải sáng và sau vài giây báo `FAULT`, vì chưa có mạch nguồn. Như vậy là chip, firmware và OLED đều tốt.
4. Vẫn với Blue Pill rời, nối `A9` vào chân `RX` của USB-UART, chung `GND`, rồi chạy thử lệnh ở mục 3.3. Phải thấy log hiện ra. Chạy thử cả hai lệnh ở mục 3.4. Cài `pyserial` bằng `python -m pip install pyserial` nếu báo thiếu.
5. Mở [bảng ghi kết quả](results/session-1/ket-qua-full.csv) bằng Excel và lưu thử, vẫn giữ định dạng CSV.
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

Trên OLED, dòng `W` là cảnh báo, dòng `F` là nguyên nhân ngắt.

### 3.2. Chụp một dạng sóng

1. Đặt các kênh và trigger theo bảng của bước đó.
2. Bấm **SINGLE**, chờ máy báo Ready hoặc Armed.
3. Làm thao tác kích.
4. So với dòng "Hợp lệ khi". Không hợp lệ thì làm lại, không lưu.
5. Lưu **ảnh PNG và CSV**, tên là mã bước cộng số lượt: `E1-1`, `E1-2`, `E1-3`. Máy không cho đặt tên thì ghi tên file của máy vào cột `file`.
6. Chụp thêm màn hình máy bằng điện thoại ở lượt 1.
7. Xóa lỗi trên board nếu bước đó làm ngắt, rồi sang lượt sau.

Quy tắc đầu dò, áp dụng cho mọi bước trừ C1:

- **Mọi kẹp mass đều kẹp vào cọc 9.** Không kẹp mass vào chỗ nào khác, vì kẹp mass của các kênh nối chung với nhau và với đất của máy.
- Kênh đo dòng là đầu dò ở **cọc 8, để X1**. Các kênh khác để **X10**. Chỉnh hệ số trên máy cho khớp với công tắc trên đầu dò.
- Kênh đo dòng: 100 mV là khoảng 1 A.
- Máy chỉ có 2 kênh: dùng CH1 và CH2 của bảng. Riêng bước nào cần thêm kênh thì có ghi.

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

- Số đo điền vào cột `so_do` của [ket-qua-full.csv](results/session-1/ket-qua-full.csv), đúng dòng có mã bước. Điền số với dấu chấm thập phân, đơn vị đã ghi sẵn.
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
| A | Đấu bộ tải, chỉnh OVP | 25 | Không |
| B | Hiệu chuẩn, kiểm tra sai số, công suất tự tiêu thụ | 45 | Không |
| C | Ripple, khởi động, mất nguồn | 30 | Có |
| D | Sụt áp, dòng liên tục | 30 | Một lần |
| E | Ngắt bằng phần mềm | 60 | Có |
| F | Ngắt quá dòng bằng phần cứng | 35 | Có |
| G | Tải đại diện | 20 | Có |
| H | Ngược cực, trả đồ | 20 | Không |

Hàn khoảng 4 giờ, đo khoảng 4 giờ 25 phút, tổng gần **8 giờ rưỡi**, chưa tính nghỉ và sửa lỗi.

> **Nên tách thành hai buổi:** buổi đầu chỉ hàn, làm tới hết phần P, chỉ cần mỏ hàn, đồng hồ và nguồn 12 V. Buổi sau mới mượn máy hiện sóng và làm từ phần A. Nếu hàn lỗi thì còn thời gian sửa hoặc mua lại linh kiện. Nếu bắt buộc làm trong một ngày, xem mục 5.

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

**P5. Thử nhanh các chức năng.** Nối bộ tải theo bước A0, dây S **4→8**, giới hạn 1,5 A, nguồn 12,0 V.

1. Nhấn `ON/OFF`: OLED báo `OUTPUT ON`, J2 có khoảng 12 V, `Iload` khoảng 0,6 A. Ghi `P5-on`.
2. Nhấn `ON/OFF` lần nữa: tải tắt. Ghi `P5-off`.
3. Nhấn ngắn `MENU/OK`, thử `UP`, `DOWN`, rồi giữ `MENU/OK` để thoát.
4. Sờ gần (không chạm) các IC nguồn: không được có mùi khét hay nóng rát.
5. Chụp hai mặt board, lưu `photo/board-truoc.jpg`, `photo/board-sau.jpg`.

Tới đây board đã sẵn sàng để đo. Nếu tách hai buổi thì dừng ở đây.

### Phần A. Đấu bộ tải và chỉnh OVP

**A0. Đấu dây ban đầu.** Nguồn đang tắt. Phần nào đã nối ở P5 thì kiểm tra lại.

1. Nối năm dây đã dán nhãn: NGUỒN+, J1+, J1−, J2+ và J2−. Trên J1, cực + ở phía trên. Trên J2, cực + ở **phía dưới**.
2. Gắn dây B 10→11. Không gắn dây S.
3. Nối USB-UART và chạy log theo mục 3.3.
4. Chụp ảnh toàn bộ bàn đo, lưu `photo/ban-do.jpg`.
5. Ghi model nguồn, máy hiện sóng, hai đồng hồ vào các dòng `A0-nguon`, `A0-scope`, `A0-dmm1`, `A0-dmm2`. Ghi mã commit vào `A0-commit`, lấy bằng lệnh:

```powershell
git rev-parse --short HEAD
```

**A1. Đo nguội.** Rút dây J1+ và J2+ khỏi board. Đồng hồ ở thang thông mạch, que đỏ ở điểm đo, que đen ở `GND`. Đo J1+, J2+, `V_PROT`, `5V`, `3V3`.

- Ghi `ok` vào `A1`.
- **Hợp lệ khi:** không điểm nào kêu liên tục (kêu một thoáng do tụ nạp là bình thường).
- **Nếu kêu:** dừng, tìm chỗ chập. Không cấp nguồn.
- Nối lại J1+ và J2+.

**A2. Đo hai rail.**

1. Nguồn: **5,0 V**, giới hạn dòng **0,5 A**. Bật nguồn.
2. Chờ OLED hiện `READY`.
3. Đồng hồ đo áp, que đen ở `GND`: đo `5V` và `3V3`. Ghi `A2-5V-vin5`, `A2-3V3-vin5`.
4. Vặn nguồn lên **12,0 V**, đo lại. Ghi `A2-5V-vin12`, `A2-3V3-vin12`.

- **Hợp lệ khi:** `5V` trong 4,75–5,25 V, `3V3` trong 3,20–3,40 V.
- **Nếu nguồn báo CC liên tục hoặc OLED không sáng:** tắt nguồn, kiểm tra cầu chì F1 và cực tính.

**A3. Chỉnh ngưỡng quá áp bằng RV1.** Đồng hồ đo áp đặt thẳng lên hai vít J1.

1. Nguồn 14,0 V, giới hạn 0,5 A, tải tắt.
2. Vặn nguồn lên thật chậm, mỗi lần khoảng 0,05 V. OLED báo `FAULT`, `OVL` trước đó là bình thường, vặn tiếp.
3. Tới khi **OLED tắt hẳn** thì dừng, đọc đồng hồ. Đó là ngưỡng OVP. Tới 16,5 V mà chưa tắt thì cũng dừng.
4. Vặn nguồn về 14 V cho OLED sáng lại.
5. Ngưỡng chưa nằm trong **15,9–16,1 V** thì xoay RV1 **5 vòng** theo một chiều rồi làm lại từ bước 2. Nếu ngưỡng đi xa hơn 16,0 V thì xoay chiều ngược lại. Mỗi vòng đổi khoảng 0,03 V; vít có khoảng 25 vòng.
6. Khi đã đạt, đo ngưỡng **3 lần** không chạm RV1. Ghi `A3-1`, `A3-2`, `A3-3`.
7. Từ trạng thái OLED tắt, hạ nguồn chậm tới khi OLED sáng lại, ghi `A3-ve`.

- **Nếu hết vòng mà chưa tới 15,9 V:** chấp nhận được từ 15,75 V, ghi chú lại. Thấp hơn thì phần mềm không kịp ngắt trước ở 15,6 V.
- **Nếu ngưỡng cao hơn 16,4 V:** phải hạ xuống, vì D1 và D19 bắt đầu dẫn từ 16,7 V.

**A4. Điện áp rail ở 15 V.** Nguồn 15,0 V. Không cần bật tải, OLED có báo `OVL` cũng không sao. Đo `5V`, `3V3`. Ghi `A4-5V-vin15`, `A4-3V3-vin15`.

### Phần B. Hiệu chuẩn

**B1. Chạy script hiệu chuẩn.**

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

**B2. Nạp giá trị hiệu chuẩn.**

1. Mở [board_cal.c](../firmware/src/platform/board_cal.c), dán dòng đó vào bảng `boards[]`, ngay trên dòng `};`.
2. Nguồn 12 V, tải tắt, build và nạp theo mục 3.4. Rút ST-Link.

**B3. Kiểm tra sau hiệu chuẩn.**

1. Tắt nguồn, dây S **3→8**, nguồn **5,0 V**, giới hạn 1,5 A, bật nguồn.

```powershell
python verification/calibration/calibrate.py COM5 board1 --check
```

2. Làm theo script ở 5, 10, 15 V. Điểm 5 V phải chỉnh để đồng hồ tại J1 chỉ 5,00–5,05 V.
3. Điểm dòng: tắt tải, tháo dây S, đồng hồ đo dòng que đỏ cọc 4, que đen cọc 8, vặn nguồn tới 0,50 A (khoảng 10,3 V).
4. Script tự lưu số liệu vào `verification/results/`. Ghi `dat` hoặc `khong dat` vào `B3`.
5. Mở lại log UART theo mục 3.3.

- **Nếu không đạt:** kiểm tra chỗ đặt que, chạy lại B3 một lần. Vẫn không đạt thì ghi lại và đi tiếp, các phép đo thời gian không phụ thuộc nhiều vào sai số này.

**B4. Công suất tự tiêu thụ.** Làm sau hiệu chuẩn, vì trước đó board có thể đọc lệch và tự ngắt ở 5 V hoặc 15 V. Tắt nguồn, giới hạn 0,5 A. Tháo dây B, mắc đồng hồ đo dòng vào chỗ đó: que đỏ cọc 10, que đen cọc 11. Không gắn dây S.

| Nguồn (đo tại J1) | Tải tắt, ghi dòng vào | Nhấn ON, ghi dòng vào |
| --- | --- | --- |
| 5,0 V | `B4-5-off` | `B4-5-on` |
| 10,0 V | `B4-10-off` | `B4-10-on` |
| 15,0 V | `B4-15-off` | `B4-15-on` |

Mỗi điểm chờ 5 giây cho ổn định. Giới hạn 2 W tương ứng 0,40 A, 0,20 A và 0,133 A. Xong tắt nguồn, gắn lại dây B.

### Phần C. Ripple, khởi động, mất nguồn

**C1. Ripple.** Không gắn dây S, tải tắt, giới hạn 0,5 A. Riêng bước này dùng một đầu dò **X1**, kẹp mass vào chân `GND` **cạnh chân `5V`**, dây mass càng ngắn càng tốt. Tháo các đầu dò khác.

| Cài đặt | Giá trị |
| --- | --- |
| CH1 | AC, X1, giới hạn băng thông 20 MHz, 10 mV/ô |
| Thời gian | 10 µs/ô |
| Trigger | Auto |
| Đo tự động | Peak-Peak |

| Đầu dò ở | Nguồn 5,0 V | Nguồn 15,0 V | Giới hạn |
| --- | --- | --- | --- |
| `5V` | `C1-5V-vin5` | `C1-5V-vin15` | 50 mVpp |
| `3V3` | `C1-3V3-vin5` | `C1-3V3-vin15` | 20 mVpp |

Mỗi ô lưu một ảnh và CSV theo đúng mã, và ghi số Peak-Peak (mV).

**C2. Khởi động.** Không gắn dây S. Giới hạn dòng của nguồn 1,5 A.

| Kênh | Điểm đo | Thang |
| --- | --- | --- |
| CH1 | Cọc 11 (V_in) | 5 V/ô |
| CH2 | `3V3` | 1 V/ô |
| CH3 | `5V` | 1 V/ô |
| CH4 | `EN` | 2 V/ô |

Thời gian 20 ms/ô, trigger CH1 cạnh lên 3 V, đặt ở ô thứ 2 từ trái. Tất cả X10, DC, tắt giới hạn băng thông.

1. Nguồn đặt sẵn 5,0 V, ngõ ra tắt, chờ 10 giây cho tụ xả.
2. Bấm SINGLE, bật ngõ ra của nguồn. Lưu `C2-5-1`. Làm 3 lượt.
3. Đặt nguồn 15,0 V, làm 3 lượt `C2-15-1` đến `C2-15-3`.

Dùng con trỏ đo từ lúc CH1 đạt 90% tới lúc cả CH2 và CH3 đã ổn định, ghi vào dòng cùng tên file. Ghi đỉnh lớn nhất của CH3 và CH2 vào `C2-dinh-5V`, `C2-dinh-3V3`.

- **Hợp lệ khi:** thấy trọn đoạn từ 0 tới ổn định, và `EN` ở 0 suốt.
- **Nếu nguồn không có nút bật ngõ ra:** rút và cắm dây NGUỒN+ ở cọc nguồn.
- Máy 2 kênh: chạy lượt đầu với CH2 ở `3V3`, sau đó lặp lại với CH2 ở `5V`, thêm đuôi `-5V` vào tên.

**C3. Mất nguồn khi đang có tải.** Dây S **4→8**. Nguồn 12,0 V, giới hạn 1,5 A.

| Kênh | Điểm đo | Thang |
| --- | --- | --- |
| CH1 | Cọc 11 (V_in) | 5 V/ô |
| CH2 | Cọc 1 (V_load) | 5 V/ô |
| CH3 | `EN` | 2 V/ô |
| CH4 | `PG` | 2 V/ô |

Thời gian 5 ms/ô, trigger CH1 cạnh xuống 10 V.

1. Nhấn `ON/OFF` bật tải. SINGLE. Tắt ngõ ra của nguồn. Lưu `C3-1`.
2. Chờ 3 giây, bật lại ngõ ra của nguồn, **không nhấn nút nào**. Chờ 5 giây. Ghi OLED vào `C3-1`.
3. Làm 3 lượt.

- **Đúng khi:** OLED về `READY`, tải vẫn tắt.

**C4. Reset vi điều khiển khi đang có tải.** Giữ dây và kênh như C3. Đổi trigger sang CH2 cạnh xuống 6 V, 1 ms/ô. Bật tải, SINGLE, nhấn RESET trên Blue Pill của board. Lưu `C4-1`, ghi OLED sau 5 giây vào `C4-sau`.

- **Đúng khi:** tải tắt ngay, sau đó OLED về `READY`, tải vẫn tắt.

**C5. Chu kỳ cập nhật màn hình.** Đầu dò CH1 X10 ở chân `SCL` của J3 (chân thứ 3 từ trái). 2 V/ô, 50 ms/ô, trigger CH1 cạnh xuống 1,5 V. Lưu `C5-1`, ghi khoảng cách giữa hai cụm xung. Giới hạn 200 ms, dự kiến khoảng 100 ms.

### Phần D. Sụt áp và dòng liên tục

Đồng hồ đo dòng thay chỗ dây S, que đen luôn ở cọc 8. Đồng hồ đo áp ở thang mV, que đỏ **vít J1 +**, que đen **vít J2 +**: số đọc được chính là sụt áp trên board.

Nhấn RESET trên board cho về RESISTIVE. Giới hạn dòng của nguồn 1,5 A.

**D1. Bốn điểm làm việc.** Mỗi điểm: tắt tải, chuyển que, đặt nguồn, bật tải, chờ 10 giây, ghi.

| Mã | Que đỏ đo dòng | Nguồn | Dòng dự kiến |
| --- | --- | --- | --- |
| `D1-a` | Cọc 6 | 5,0 V tại J1 | 0,48 A |
| `D1-b` | Cọc 4 | 10,0 V tại J1 | 0,50 A |
| `D1-c` | Cọc 4 | 15,0 V tại J1 | 0,74 A |
| `D1-d` | Cọc 6 | Vặn tới khi đồng hồ chỉ **0,90 A** (khoảng 9,3 V) | 0,90 A |

Mỗi điểm ghi bốn số: dòng trên đồng hồ (`-I`), sụt áp mV (`-dV`), và `Iload`, `Vdrop` trên OLED (`-oI`, `-oV`). Chụp một ảnh OLED.

**D2. Hệ số đo dòng của máy hiện sóng.** Giữ nguyên điểm `D1-d` đang chạy.

1. CH1: cọc 8, X1, mass ở cọc 9, DC, 20 mV/ô, giới hạn băng thông 20 MHz, 10 ms/ô, đo tự động Mean.
2. Ghi dòng trên đồng hồ vào `D2-I`, số Mean vào `D2-U`. Lưu ảnh `D2-1`.

Điện trở 0,1 Ω có sai số 5% nên phải có cặp số này mới đổi được mV sang A ở phần E và F. **Không được bỏ bước này.**

**D3. Chạy liên tục 0,90 A trong 15 phút.** Vẫn giữ điểm `D1-d`. Ở phút 0, 5, 10, 15 ghi sụt áp mV vào `D3-0`, `D3-5`, `D3-10`, `D3-15`, còn dòng và nhiệt độ (nếu có đầu dò) vào cột `ghi_chu`. Trong lúc chờ, người B chép dữ liệu đã có sang laptop và mở thử vài file.

- **Hợp lệ khi:** không có lỗi nào xuất hiện suốt 15 phút.
- Vì sao 0,90 A chứ không phải 1 A: xem mục 6.

Xong: tắt tải, tắt nguồn, tháo đồng hồ đo dòng.

### Phần E. Ngắt bằng phần mềm

Cấp điện Blue Pill dư bằng củ sạc USB. Nối `GND` của nó vào `GND` của module. Dây xung cắm vào chân `PWM` của module, đầu kia là `PB0` hoặc `PB1` theo từng bước. "**Phát xung**" nghĩa là nhấn RESET trên **Blue Pill dư**; khoảng 1 giây sau tải mới đóng.

Cài đặt chung cho E1 đến E3:

| Kênh | Điểm đo | Thang |
| --- | --- | --- |
| CH1 | Cọc 8 (dòng, X1) | 50 mV/ô |
| CH2 | Cọc 1 (V_load) | 5 V/ô |
| CH3 | `EN` | 2 V/ô |
| CH4 | Cọc 11 (V_in) | 5 V/ô |

Trigger CH1 cạnh lên 50 mV, đặt ở ô thứ 2 từ trái. Giới hạn dòng của nguồn **3 A** (hoặc mức cao nhất).

Thứ tự mỗi lượt: xóa lỗi nếu có → nhấn `ON/OFF`, OLED báo `RUNNING` → SINGLE → phát xung → lưu file → nhìn dòng `F` trên OLED và ghi.

| Mã | Cấu hình | Dây S | Dây xung | Nguồn | Thời gian/ô | Dòng trên CH1 | Mong đợi | OLED |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| **E1** | RESET board (RESISTIVE) | 5→7 | `PB0` | 9,8 V | 2 ms | 165–205 mV | Ngắt sau ≤10 ms | `OCL` |
| **E2** | RESISTIVE | 5→7 | `PB1` | 6,4 V | 20 ms | 105–140 mV | Ngắt sau 100–110 ms | `OCT` |
| **E3** | FAN | 5→7 | `PB1` | 9,5 V | 200 ms | 165–195 mV | Ngắt sau 900–910 ms | `OCT` |

Mỗi mã 3 lượt. Con trỏ 1 ở lúc dòng vượt mức, con trỏ 2 ở lúc dòng về 0. Ghi thời gian vào `E1-1` … `E3-3`, ghi mã OLED vào `E1-oled` … `E3-oled`.

- **Hợp lệ khi:** dòng nằm trong khoảng ở bảng và về 0 trước khi hết xung (20 ms với `PB0`, 2 s với `PB1`).
- **Nếu OLED báo `HWOCP` ở E1 hoặc E3:** dòng quá cao, hạ nguồn 0,3 V.
- **Nếu OLED báo `OCL` ở E2 hoặc E3:** cũng hạ nguồn 0,3 V.
- Ở E3, giữa hai lượt chờ 30 giây cho điện trở nguội. Log UART tự ghi được dòng trên 1 A một lần trong mỗi lượt, dùng để kiểm tra kênh đo dòng.

**Chuẩn bị E4 đến E7.** Tắt tải, tắt nguồn. Gắn điện trở **1 Ω** vào cọc 10 và 11, song song với dây B. Dây S **6→8**. Khi có dây B, V_in bằng áp của nguồn. Khi nhấc dây B ra, dòng tải đi qua 1 Ω làm V_in tụt nhanh khoảng 0,9 V. Dây B kẹp chặt ở cọc 10, đầu kia chỉ **chạm tay** vào vít cọc 11, cầm ở phần vỏ nhựa.

Giới hạn dòng 2 A. Kênh:

| Kênh | Điểm đo | Thang |
| --- | --- | --- |
| CH1 | Cọc 11 (V_in), dịch để 8,4 V ở giữa màn hình | 500 mV/ô, không dịch được thì 2 V/ô |
| CH2 | Cọc 1 (V_load) | 5 V/ô |
| CH3 | `EN` | 2 V/ô |
| CH4 | Cọc 8 (dòng, X1) | 50 mV/ô |

Trước mỗi mã: tắt tải, nhấn RESET trên board, vào menu sửa các dòng trong bảng rồi `Apply`. Các dòng khác giữ nguyên.

| Mã | Sửa trong menu | Trigger CH1 | Thời gian/ô | Mong đợi | OLED |
| --- | --- | --- | --- | --- | --- |
| **E4** | `UV trip` 8.40 V, `UV warn` 8.60 V | Xuống 8,4 V | 2 ms | ≤10 ms | `UVL` |
| **E5** | `UV warn` 8.40 V | Xuống 8,4 V | 100 ms | 500–510 ms | `UVT` |
| **E6** | `OV warn` 8.20 V, `OV trip` 8.40 V | Lên 8,4 V | 2 ms | ≤10 ms | `OVL` |
| **E7** | `OV warn` 8.40 V | Lên 8,4 V | 50 ms | 200–210 ms | `OVT` |

**Thao tác E4 và E5** (V_in tụt), 3 lượt mỗi mã:

1. Chạm dây B vào cọc 11 và giữ. Nguồn 8,9 V.
2. Xóa lỗi nếu có, nhấn `ON/OFF` bật tải.
3. SINGLE, rồi **nhấc dây B ra dứt khoát**. Giữ nhấc ít nhất 1 giây.
4. Lưu file, ghi thời gian vào dòng cùng tên, mã OLED vào dòng `-oled`.

**Thao tác E6 và E7** (V_in tăng), 3 lượt mỗi mã:

1. Để dây B **hở**. Vặn nguồn xuống **8,0 V**. Xóa lỗi nếu có, nhấn `ON/OFF` bật tải. Phải bật ở 8,0 V, vì khi chưa có tải thì V_in cao hơn và board sẽ báo lỗi.
2. Tải đang chạy thì vặn nguồn lên **8,9 V**. OLED phải vẫn còn bật tải, `Vin` khoảng 8,0 V.
3. SINGLE, rồi **chạm dây B vào cọc 11**, giữ chặt 1 giây.
4. Lưu file, ghi thời gian và mã OLED. Vặn nguồn về 8,0 V trước lượt sau.

- **Hợp lệ khi:** CH1 đổi mức một lần gọn, không nhảy qua lại quanh 8,4 V. Bị nảy thì làm lại.
- **Nếu OLED hiện cảnh báo `IH` hoặc ngắt `OCT`:** hạ cả hai mức nguồn 0,2 V.

**E8. Ngắt theo sụt áp.** Tắt nguồn, tháo 1 Ω khỏi cọc 10, 11, kẹp lại dây B vào cọc 11. **Tháo cầu chì F1**, gắn điện trở 1 Ω vào hai kẹp cầu chì. Đo giữa hai kẹp phải được khoảng 1 Ω. Giới hạn dòng **1,5 A**.

1. Nhấn RESET trên board. Dây S **6→7**, dây xung `PB0`, nguồn 9,0 V.
2. Kênh như E1. Trigger CH1 cạnh lên 40 mV, 2 ms/ô.
3. Bật tải, SINGLE, phát xung. Lưu `E8-1` đến `E8-3`, ghi thời gian từ lúc có dòng tới lúc dòng về 0, OLED phải báo `VDR` (ghi `E8-oled`). Giới hạn 10 ms.

**E9. Sụt áp đã có sẵn lúc bật.** Tắt tải. Dây S **6→8**. Trigger CH3 cạnh lên 1,5 V, 5 ms/ô. SINGLE rồi nhấn `ON/OFF`. Lưu `E9-1` đến `E9-3`, ghi thời gian `EN` ở mức cao. Giới hạn 30 ms, OLED báo `VDR` (ghi `E9-oled`).

**E10. Cảnh báo sụt áp mà chưa ngắt.** Tắt tải. Dây S **4→8**. Chọn profile ELECTRONIC, `Apply`, bật tải. OLED phải báo `WARNING`, dòng `W` có `VDR`, tải vẫn chạy. Chụp `photo/E10.jpg`, ghi `Vdrop` trên OLED vào `E10`.

Xong: **tắt nguồn, tháo 1 Ω, gắn lại cầu chì F4A vào F1.** Người B nhìn lại và đánh dấu `E-cauchi` trong bảng trước khi sang phần F.

### Phần F. Ngắt quá dòng bằng phần cứng

Dây S **5→7**, dây xung **`PB0`, tuyệt đối không dùng `PB1`**. Giới hạn dòng của nguồn ở mức cao nhất, ít nhất 3 A. Nhấn RESET trên board.

| Kênh | Điểm đo | Thang |
| --- | --- | --- |
| CH1 | Cọc 8 (dòng, X1) | 50 mV/ô |
| CH2 | `SHDN` (TP11) | 2 V/ô |
| CH3 | Cọc 1 (V_load) | 5 V/ô |
| CH4 | `I_SENSE` | 500 mV/ô |

**F1. Tìm ngưỡng.** Trigger CH1 cạnh lên 100 mV, 500 µs/ô.

1. Nguồn 10,5 V. Bật tải, SINGLE, phát xung.
2. Nhìn dòng `F` trên OLED. `OCL`: phần mềm ngắt, dòng chưa tới ngưỡng phần cứng. `HWOCP`: đã tới.
3. Còn `OCL` thì tăng nguồn **0,3 V**, xóa lỗi, làm lại. Không lưu file ở các lượt dò này.
4. Khi gặp `HWOCP`, lùi lại 0,3 V rồi tăng từng **0,1 V** tới khi gặp lại.
5. Lưu hai file: lượt `OCL` cuối cùng là `F1-duoi-1`, lượt `HWOCP` đầu tiên là `F1-tren-1`. Ghi điện áp phẳng của CH1 ở lượt dưới, điện áp đỉnh ở lượt trên, đơn vị mV.
6. Lặp lại bước dò 0,1 V thêm 2 lần, tên file có đuôi `-2`, `-3`.

- **Dự kiến:** ngưỡng ở 2,13–2,39 A, tức nguồn khoảng 11–12,5 V.
- **Dừng ở 13,2 V** nếu vẫn báo `OCL`: dòng đã quá 2,5 A. Ghi lại, bỏ F2.
- **Nếu CH3 tụt dần hoặc nguồn báo CC:** nguồn không cấp đủ dòng, ghi chú lại.

**F2. Thời gian ngắt.** Trigger **CH2 cạnh lên 1,5 V**, đặt ở giữa màn hình, **20 µs/ô**.

1. Nguồn **13,0 V**: 3 lượt `F2-13-1` đến `F2-13-3`.
2. Nguồn **14,5 V**: 3 lượt `F2-14-1` đến `F2-14-3`.
3. Con trỏ 1 ở lúc CH1 vượt ngưỡng trung bình tìm được ở F1. Con trỏ 2 ở lúc CH1 còn dưới 10% giá trị đỉnh. Ghi thời gian. Giới hạn 100 µs.

- **Hợp lệ khi:** thấy trọn đoạn dòng lên, `SHDN` lên, dòng về 0. Không thấy chỗ dòng lên thì đổi sang 50 µs/ô.

**F3. Giữ lỗi.** Ngay sau lượt cuối của F2, khi OLED đang báo `HWOCP`. Không dùng máy hiện sóng, chỉ nhìn OLED và ghi.

| Mã | Làm | Phải thấy |
| --- | --- | --- |
| `F3-a` | Nhấn `ON/OFF` | `ON REJECTED: STATE`, tải tắt |
| `F3-b` | Nhấn RESET trên board, chờ 5 giây | Vẫn `FAULT`, `HWOCP` |
| `F3-c` | Tắt nguồn 10 giây, bật lại, chờ 5 giây | Vẫn `FAULT`, `HWOCP` |
| `F3-d` | Giữ `MENU/OK` hơn 1 giây | `RECOVERED, OUT OFF`, tải vẫn tắt |
| `F3-e` | Nhấn `ON/OFF` | `OUTPUT ON` |

### Phần G. Tải đại diện

Rút dây xung. Nguồn **12,0 V**, giới hạn 3 A. Kênh như phần E1. Trigger CH3 (`EN`) cạnh lên 1,5 V, ở ô thứ 2. Khi nhấn ON thì SINGLE trước. Mỗi mã bật 3 lượt, rồi chụp thêm một lượt lúc tắt với trigger CH3 cạnh **xuống**, 100 µs/ô, tên có đuôi `-off`.

| Mã | Tải | Cấu hình | Thời gian/ô |
| --- | --- | --- | --- |
| **G1** | Dây S 4→8 (20 Ω) | RESISTIVE | 2 ms |
| **G2** | Dây S 4→8, thêm tụ 100 µF: chân **+** ở cọc 2, chân **−** ở cọc 8 | ELECTRONIC | 2 ms |
| **G3** | Tháo dây S và tụ. Quạt: dây **+** ở cọc 2, dây **−** ở cọc 8 | FAN | 200 ms |

Ghi đỉnh dòng (mV trên CH1) vào `G1-dinh`, `G2-dinh`, `G3-dinh`, và trạng thái OLED sau 3 giây vào `G1-oled`, `G2-oled`, `G3-oled`. Với các file `-off`, ghi đỉnh áp của CH2 vào `G1-vpk`, `G2-vpk`, `G3-vpk`.

- **Đúng khi:** OLED báo `RUNNING`, không ngắt.
- **G2, kiểm tra cực tính của tụ hai lần trước khi bật.** Cắm ngược tụ có thể nổ. Trước khi tháo tụ, tắt tải và chờ 5 giây.
- Ở G3 giữ quạt cho khỏi chạy, không để dây chạm cánh.

### Phần H. Ngược cực và trả đồ

Làm cuối cùng, sau khi đã sao lưu dữ liệu.

**H1. Sao lưu trước.** Chép toàn bộ file từ máy hiện sóng vào `raw/`, mở thử ít nhất 3 file CSV. Chép ảnh điện thoại vào `photo/`.

**H2. Ngược cực.**

1. Tắt nguồn. **Tháo hết đầu dò và mass của máy hiện sóng, USB-UART, ST-Link, dây củ sạc.** Nếu còn mass nối đất thì đảo cực có thể thành ngắn mạch.
2. Đồng hồ ở thang thông mạch: cọc âm của nguồn không được thông với cọc đất. Nếu thông thì tháo thanh nối đất, không tháo được thì **bỏ bước H2**.
3. Dây S 3→8. Đổi chỗ hai dây ở J1: dây J1+ vào vít −, dây J1− vào vít +.
4. Nguồn **5,0 V**, giới hạn dòng **0,1 A**. Bật 10 giây. Ghi dòng của nguồn (`H2-5-I`), áp `V_PROT` so với `GND` (`H2-5-V`).
5. Tăng lên **12,0 V**, 10 giây, ghi `H2-12-I`, `H2-12-V`. Tắt nguồn.
6. Đấu lại đúng cực, nguồn 12 V, giới hạn 0,5 A. Bật nguồn, bật tải. Ghi OLED vào `H2-sau`.

- **Đúng khi:** OLED không sáng lúc ngược cực, `V_PROT` gần 0 V, dòng dưới 0,02 A, và board chạy bình thường sau khi đấu lại.
- **Nếu nguồn báo CC:** tắt ngay, ghi lại.

**H3. Trước khi về.**

- [ ] Cột `so_do` không còn ô trống ở các bước đã làm. Bước bỏ qua thì ghi `bo qua` và lý do.
- [ ] Số file trong `raw/` khớp với bảng, mở được.
- [ ] File `uart.txt` có dữ liệu tới cuối phiên.
- [ ] Dòng hiệu chuẩn đã nằm trong `board_cal.c`.
- [ ] Sao lưu cả thư mục `session-1` sang điện thoại hoặc máy thứ hai.
- [ ] Chụp ảnh thiết bị mượn lúc trả, kiểm đủ đầu dò và dây.

## 5. Nếu thiếu thời gian

Bỏ theo thứ tự này: G3 → C5 → E10 → H2 → E9 → D3 rút còn 5 phút → các bước 3 lượt rút còn 2 lượt.

**Nếu hàn và đo trong một ngày:** hàn xong lúc nào thì tính theo số giờ còn lại.

| Còn lại sau phần P | Làm |
| --- | --- |
| Từ 4 giờ rưỡi | Đủ các phần |
| Khoảng 3 giờ | Bỏ theo thứ tự ở trên, mỗi bước 2 lượt |
| Khoảng 2 giờ rưỡi | Chỉ các bước "không bỏ" bên dưới |
| Dưới 2 giờ | Làm A3, B, rồi hẹn lại buổi khác. Đừng đo vội phần F |

Nếu phần P bị kẹt quá 1 giờ ở một khối mà chưa tìm ra lỗi, gọi lại nơi cho mượn để dời phần đo.

Không bỏ: A3, B, D1-d, D2, E1, E4, E8, F1, F2. Đây là các bước cho PR-PERF-04 đến 13, và sau khi trả thiết bị thì không làm lại được.

Nếu hỏng một bước quá 10 phút thì ghi chú, sang bước sau, cuối phiên quay lại.

## 6. Giới hạn của phiên đo này

Ghi đúng các điểm này khi viết báo cáo:

- **Chưa chạy liên tục được đúng 1 A (PR-PERF-02).** Firmware chỉ cho đặt `I warn` tối đa 0,95 A, vượt mức này quá 0,99 giây là ngắt. Phiên này đo ở 0,90 A. Sụt áp tại 1 A và 2 A (PR-PERF-12, 13) được **suy ra** từ điện trở đường công suất đo ở 0,90 A, không phải đo trực tiếp.
- **Sai số đo dòng trên 1 A (PR-PERF-06)** chỉ có số tham chiếu từ máy hiện sóng, thường sai vài phần trăm. Số liệu đó để tham khảo, chưa đủ để kết luận ±0,05 A.
- **Sai số `V_load` dưới 5 V (PR-PERF-05)** chưa đo, vì board không chạy khi V_in dưới 5 V.
- **E6 và E7 thử quá áp ở 8,4 V** bằng ngưỡng đã hạ xuống. Kết quả dùng cho thời gian phản ứng, không dùng cho sai số ở 15,6 V.
- **Ripple và khởi động** đo với mức tiêu thụ thật của board, chưa đo ở mức tối đa 300 mA và 200 mA của hai rail.
- Dòng rò khi tắt, hiệu suất bộ nguồn, xung quá áp đầu vào và nhiệt độ môi trường khác nhau chưa nằm trong phiên này.
- Kích thước, khối lượng và chi phí (TS-IN-08) đo ở nhà, không cần thiết bị mượn.

## 7. Đối chiếu với Test Specification

| Bước | Phép thử | Yêu cầu |
| --- | --- | --- |
| P1–P5 | Kiểm tra lúc lắp ráp, không thay phép thử nào | — |
| A2, A4, C1 | TS-HW-02 | PR-PWR-01 |
| A3, H2 | TS-HW-01 | HW Spec mục 2 |
| B4 | TS-IN-06 | PR-PWR-04 |
| B1–B3 | TS-HW-04, 05 | PR-PERF-04 đến 07 |
| C2, C3, C4 | TS-HW-03, 06, TS-SW-08 | PR-PWR-01, 02 |
| C5 | TS-IN-05 | PR-PERF-08 |
| D1, D3 | TS-IN-01, 02 | PR-PERF-01, 02, 06, 07, 12, 13 |
| E1–E9 | TS-IN-04 | PR-PERF-11; E3 thêm PR-PERF-03 |
| E10 | TS-SW-05 | FR-08 |
| F1, F2 | TS-HW-09, TS-IN-03 | PR-PERF-09, 10 |
| F3 | TS-HW-08, TS-SW-07, 08 | FR-11 |
| G1–G3 | TS-IN-07, TS-HW-10 | UC-07 |
