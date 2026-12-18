# Phiếu kiểm tra board trước khi cấp nguồn

Lập từ 12 ảnh chụp mặt trên của board v1.0, chưa cầm board trực tiếp. Ô `[x]` là đã xác nhận qua ảnh chụp gần. Ảnh không cho biết mặt dưới và mối hàn nguội.

Đây là bước P1 đến P3 của [test plan](test-plan.md). **Không cấp nguồn cho tới khi xong P1 và P2.** Kết quả ghi vào [ket-qua.csv](results/session-1/ket-qua.csv), dòng có mã ghi trong bảng.

![Vị trí cần kiểm tra](img/board-kiem-tra.jpg)

Cầm board đúng chiều như ảnh: J1 ở góc trên bên trái, J2 ở góc trên bên phải. Mọi hướng "trái, phải, trên, dưới" bên dưới tính theo chiều này. Đỏ là sai, xanh là điểm bất tiện. Vàng là chỗ ảnh đầu tiên không đủ rõ, nay ảnh chụp gần đã xác nhận xong.

## P1. Soi linh kiện

Cần: kính lúp hoặc camera điện thoại phóng to. Mở [sơ đồ linh kiện tương tác](../hardware/dc-power-protection-system/bom/ibom_dc-power-protection-system.html) trên laptop: bấm vào mã linh kiện thì vị trí và chiều trên board sáng lên.

| Xong | Số | Linh kiện | Phải thấy | Nếu sai |
| --- | --- | --- | --- | --- |
| [ ] | 1 | **U2** (TL431) | Dấu chân 1 trên thân ở góc **trên bên phải**, cạnh tam giác trắng. Đang **ngược 180°**: chữ "431AC" đọc xuôi, hàn đúng thì chữ phải lộn ngược | Gỡ ra, xoay 180°, hàn lại |
| [x] | 2 | D3 (1N4742A) | Vạch đen ở bên **trái** | Gỡ ra, đổi chiều |
| [x] | 3 | D4 (SS14) | Vạch ở bên **trái** | Gỡ ra, đổi chiều |
| [x] | 4 | D21 (SS14) | Vạch ở bên **trái** | Gỡ ra, đổi chiều |
| [x] | 5 | D16 (SS34) | Vạch ở phía **trên**, gần J2 | Gỡ ra, đổi chiều |
| [x] | 6 | D20 (SS14) | Vạch ở phía **dưới** | Gỡ ra, đổi chiều |
| [x] | 7 | Q5 (2N3904) | Mặt phẳng quay xuống **dưới** | Gỡ ra, đổi chiều |
| [x] | 8 | Q6 (2N3904) | Mặt phẳng quay lên **trên** | Gỡ ra, đổi chiều |
| [x] | 9 | D5, mối hàn bên phải | Thiếc phủ kín pad, không có gai chạm chỗ khác | Hàn lại |
| [ ] | 10, 11 | J1, J2 | Miệng đang quay vào trong board. Thử luồn dây 0,75 mm²: phải vào được, không có đồng hở gần cầu chì hay Q6 | Gỡ ra, quay miệng ra mép board |
| [ ] | 12 | Điểm đo `SHDN` (TP11) | Nên có chân để móc đầu dò ở test 6 | Hàn một chân kim, nhô lên khoảng 8 mm. Không hàn thì lúc đo cần một người giữ đầu dò |
| [ ] | 13 | `GND`, `4V`, `5V`, `3V3`, `PG`, thêm `V_PROT` | Lỗ trống cũng dùng được, chạm que đồng hồ vào vòng kim loại | Không bắt buộc. Nên hàn chân cho một điểm `GND` để kẹp que đen |
| [ ] | — | C5, C6, C7, D15, D16, D19, L1, L2 | Thiếc bám lên cả chân linh kiện và pad. Ảnh chụp từ trên không thấy rõ thiếc ở các chỗ này | Chấm thêm thiếc |
| [ ] | — | Quanh R13, C7, D19 | Sạch. Trong ảnh có vài sợi mảnh và vụn sáng, chưa rõ là xơ bụi hay thiếc | Chải bằng cồn và bàn chải mềm |
| [ ] | — | Mặt dưới | Không có cầu thiếc, mọi chân xuyên lỗ đều có thiếc | Hàn lại |

U2 ngược thì mạch mất điện áp chuẩn 2,5 V: ngắt quá áp và ngắt quá dòng bằng phần cứng không tác động, tải cũng không bật được. Gỡ U2 bằng máy khò là dễ nhất. Chỉ có mỏ hàn thì cho nhiều thiếc lên cả hai hàng chân rồi hơ đều hai bên tới khi IC tự rời, không cạy mạnh kẻo bong đường đồng.

J1 và J2 quay miệng hướng nào thì cực tính vẫn vậy: J1 có **+ ở trên**, J2 có **+ ở dưới**. D1, D15, D19 là loại hai chiều, gắn chiều nào cũng được.

Ảnh chụp gần cũng cho thấy D2, D5, D9, D10, U1, U3, U4, U7, U10, Q1, Q2 đúng chiều. Các điện trở dán đọc được đều khớp thiết kế.

Soi và sửa xong thì ghi `ok` vào `P1`, việc đã sửa ghi vào cột `ghi_chu`.

## P2. Đo nguội

Chưa nối nguồn, chưa cắm Blue Pill và OLED. Đồng hồ ở thang thông mạch, que đen ở `GND`, que đỏ lần lượt ở từng điểm.

| Xong | Điểm | Phải thấy |
| --- | --- | --- |
| [ ] | J1+ | Không kêu liên tục |
| [ ] | J2+ | Không kêu liên tục |
| [ ] | `V_PROT` | Không kêu liên tục |
| [ ] | `4V`, `5V`, `3V3` | Không kêu liên tục |

Kêu một thoáng rồi tắt là do tụ nạp, bình thường. Kêu liên tục thì tìm chỗ chập, không cấp nguồn. Đạt hết thì ghi `ok` vào `P2`.

## P3. Cấp nguồn lần đầu

Vẫn **chưa cắm Blue Pill và OLED**, không nối tải. Nguồn nối vào J1, cực + phía trên. Nguồn báo CC liên tục hoặc có mùi khét thì tắt ngay.

| Xong | Nguồn vào | Giới hạn dòng | Đo, so với `GND` | Phải được | Ghi |
| --- | --- | --- | --- | --- | --- |
| [ ] | 5,0 V | 0,2 A | `V_PROT` | Thấp hơn nguồn không quá 0,1 V | `P3-VP` |
| [ ] | 5,0 V | 0,2 A | **Điện áp chuẩn**: chân dưới của điện trở to R9, ngay phía trên U2 | **2,47–2,52 V** | `P3-REF` |
| [ ] | 12,0 V | 0,2 A | `4V` | 3,7–4,1 V | `P3-4V` |
| [ ] | 12,0 V | 0,2 A | `5V` | 4,75–5,25 V | `P3-5V` |
| [ ] | 12,0 V | 0,2 A | `PG` | 3,0–5,5 V | `P3-PG` |
| [ ] | 12,0 V | 0,2 A | J2+ so với J2− | Dưới 0,5 V | `P3-J2` |
| [ ] | Vặn lên từ từ, **không quá 16,5 V** | 0,2 A | `V_PROT` | Sụt hẳn xuống khi nguồn ở 14,8–16,5 V. Ghi áp nguồn lúc đó | `P3-ovp` |

| Nếu | Làm |
| --- | --- |
| Nguồn báo CC | Tắt ngay. Kiểm tra chiều Q1, Q2 và cầu thiếc |
| `V_PROT` bằng 0 | Kiểm tra cầu chì, chiều U1, U2, giá trị R4, R5, R7 |
| Điện áp chuẩn không gần 2,5 V | Dừng, U2 vẫn sai hoặc hỏng. **Không tăng nguồn lên 12 V** |
| `5V` cao hơn 5,25 V | Tắt ngay, kiểm tra R12 (22k) và R13 (3k). Cắm Blue Pill vào lúc này có thể hỏng nó |
| `4V` bằng 0 | Kiểm tra U3, L1, C4 |
| `4V` đúng mà `5V` chỉ khoảng 3,5–3,8 V | U4 chưa chạy, kiểm tra U4, L2, D4 |
| `PG` gần 0 V | Một kênh giám sát báo hỏng. Đo lại điện áp chuẩn, rồi kiểm tra U10, R53, R54, R56, R57 |
| J2 có 12 V | Công tắc tải bị thông. Kiểm tra Q3, Q4, Q5, Q6, R24 |
| `V_PROT` không sụt ở 16,5 V | Vặn nguồn xuống, kiểm tra U1, R3, R2. Không đi tiếp khi chưa sửa xong |

Đạt hết thì làm tiếp bước **P4** trong [test plan](test-plan.md). Ngưỡng ngắt quá áp được chỉnh chính xác ở bước M3.
