# Mô phỏng mạch tương tự

Các script mô phỏng ngspice cho những tính toán trong [Hardware Specification](../../docs/hardware-specification.md). Mô phỏng dùng thư viện `ngspice.dll` đi kèm KiCad, gọi trực tiếp từ Python qua `ctypes` (`ngs.py`), không cần cài thêm gói nào.

## Cách chạy

Cần Python 3 và KiCad 10 cài ở thư mục mặc định. Nếu KiCad nằm chỗ khác, đặt biến môi trường `KICAD_BIN` trỏ tới thư mục `bin` của KiCad.

```text
cd verification/simulations
python ovp_r3.py                 # vài giây
python q6_be_clamp.py            # khoảng 1 phút
python inrush.py proposed        # quét 81 trường hợp, vài phút; ghi results/inrush_proposed.json
```

## Danh sách mô phỏng

| Script | Nội dung | HW Spec | Kết quả lưu |
| --- | --- | --- | --- |
| `ovp_r3.py` | `V_in` nhảy 15 → 24 V khi đang chạy; so sánh R3 = 100 kΩ và 10 kΩ về thời gian D1 dẫn và năng lượng D1 hấp thụ | Mục 2, hàng "Ngắt quá áp" | `results/ovp_r3.txt` |
| `q6_be_clamp.py` | Ứng suất ngược B-E của Q6 khi bật tải, dòng nạp tụ tải 100/220 µF và thời gian ngắt Power Switch; so sánh mạch trước sửa và mạch rev 1.0 (D14 + D21, R47 = 47 Ω) | Mục 4, "Giới hạn tốc độ đóng" | `results/q6_be_clamp.txt` |
| `inrush.py` | Quét dòng nạp tụ khi bật tải theo `V_in` (5/12/15 V), điện trở nguồn (0,05/0,2/0,5 Ω) và tụ tải (0–470 µF), kèm mô hình đáp ứng INA180A3 để xét HW_OCP có tác động không | Mục 4, bảng kết quả theo tụ tải | `results/inrush_current.json`, `results/inrush_proposed.json` |
| `ngs.py` | Hàm dùng chung: nạp ngspice, chạy netlist, đọc vector kết quả | — | — |

## Mức khớp với schematic rev 1.0

- `ovp_r3.py`: khớp giá trị R3 = 10 kΩ và ngưỡng OVP 16,0 V của schematic.
- `q6_be_clamp.py`, biến thể `fix`: khớp mạch lái Power Switch của schematic rev 1.0. Biến thể `current` là mạch trước khi sửa, giữ lại để so sánh.
- `inrush.py`: biến thể `proposed` có mạch làm chậm (R25 220 kΩ, R24 2,2 MΩ, C19 10 nF) nhưng **chưa có D14, D21 và R47 = 47 Ω** của bản sửa sau. Ở các điểm trùng nhau với `q6_be_clamp.py` (12–15 V, 100–220 µF), dòng đỉnh hai script lệch nhau dưới khoảng 0,1 A. Biến thể `current` là mạch đóng nhanh ban đầu (R25 1 kΩ), cho thấy vì sao phải làm chậm tốc độ đóng.

## Giới hạn của mô hình

- MOSFET AOD4185 và AO4435 dùng mô hình VDMOS gần đúng theo datasheet, không phải mô hình của nhà sản xuất.
- Comparator LM393 được mô hình bằng công tắc lý tưởng có trễ khoảng 1 µs; INA180A3 bằng một cực 150 kHz và giới hạn slew 2 V/µs.
- Không có ký sinh của PCB, dây nối và nguồn thật; nguồn được mô hình bằng điện trở trong và điện cảm 1 µH.
- Kết quả là bằng chứng thiết kế, không thay cho phép đo trên mẫu thử theo Test Specification.
