# Concept hệ thống giám sát và bảo vệ đường nguồn DC

> Trạng thái: đồng bộ nội dung theo Product Requirements phiên bản 2 ngày 2026-11-05, giữ các quyết định kiến trúc và phạm vi đã thống nhất. Tài liệu tóm tắt ý tưởng và phạm vi; yêu cầu chi tiết nằm trong [`product-requirements.md`](product-requirements.md), kiến trúc và hành vi nằm trong [`design-specification.md`](design-specification.md).

## 1. Mục tiêu

Dự án xây dựng một thiết bị đặt giữa nguồn DC và tải DC để:

- truyền năng lượng từ nguồn tới tải;
- đo trạng thái điện của đường công suất;
- cung cấp thông tin cho người dùng;
- ngắt tải khi phát hiện điều kiện không an toàn.

Thiết bị không điều chỉnh điện áp công suất cấp cho tải thành một mức cố định và không thay thế nguồn DC bên ngoài. Nguồn điện tử nội bộ vẫn tạo các rail 5 V và 3,3 V để nuôi các khối điều khiển, đo lường và giao diện.

## 2. Ranh giới hệ thống

Nguồn và tải đều nằm ngoài phạm vi thiết kế. Thiết bị chỉ làm việc với điện áp DC thấp; việc chuyển đổi từ điện lưới AC sang DC thuộc về adapter bên ngoài.

```text
Nguồn DC ngoài ──> [ hệ thống giám sát và bảo vệ ] ──> Tải DC ngoài
```

Sản phẩm cuối phải được triển khai trên PCB và kiểm thử thực tế. Breadboard hoặc module chỉ dùng để thử từng khối trong quá trình phát triển.

## 3. Đầu vào và đầu ra

Hệ thống có hai loại luồng:

- **Công suất:** nhận năng lượng từ nguồn DC và truyền tới tải qua đường công suất có khả năng đóng/ngắt.
- **Thông tin:** nhận lệnh và cấu hình vận hành qua Buttons; trả về giá trị đo, trạng thái và cảnh báo qua Display. Bản triển khai dùng bốn nút nhấn và màn hình OLED 128×64 giao tiếp I²C (Hardware Specification mục 5.14–5.15).

Tải vật lý không phải một phần của hệ thống. Cấu hình vận hành xác định các ngưỡng cảnh báo/ngắt áp, dòng và sụt áp, cùng thời gian cho phép của cảnh báo thấp áp, quá áp và dòng cao; không thay đổi các giới hạn chung của thiết bị.

## 4. Đại lượng cần đo

- `V_in`: điện áp tại đầu nối nguồn vào của PCB, trước Input Protection.
- `V_load`: điện áp tại đầu nối tải ra của PCB, sau Power Switch.
- `I_load`: dòng đi trên nhánh tải, không bao gồm dòng tự tiêu thụ của thiết bị.
- `V_drop = V_in − V_load`: độ sụt áp toàn đường công suất giữa hai đầu nối PCB khi công tắc công suất đang bật, bao gồm Input Protection nhưng không bao gồm dây bên ngoài. Không dùng chênh lệch này để đánh giá sụt áp đường dẫn khi công tắc tắt.

Đầu vào đo `V_in` có bảo vệ phù hợp trong khối Voltage Sensing vì lấy mẫu trước Input Protection. Điện áp sau Input Protection được gọi là `V_protected`, không đồng nhất với `V_in` và chưa yêu cầu thêm kênh đo riêng.

Không thể kết luận lỗi chỉ từ một đại lượng. Ví dụ, `V_load` thấp có thể do quá tải, nguồn bị sụt áp hoặc công tắc đã tắt. Hệ thống phải xét đồng thời các giá trị đo, trạng thái công tắc và cấu hình đang dùng.

## 5. Nguyên lý hoạt động

Thiết bị truyền thẳng điện áp thay vì điều chỉnh điện áp đầu ra:

```text
Công tắc bật:  V_load ≈ V_in − V_drop
Công tắc tắt:  thiết bị không chủ động truyền năng lượng tới tải
```

Tải phải tương thích với nguồn đang kết nối. Cấu hình vận hành không biến đổi điện áp; nó chỉ xác định miền bình thường, miền cảnh báo và điều kiện ngắt.

Khi cấp nguồn/reset, hệ thống nạp cấu hình mặc định và giữ đầu ra OFF. Chỉ bật tải khi đạt điều kiện READY và có lệnh ON của người dùng. Cho phép áp dụng thay đổi cấu hình trong READY hoặc FAULT; bộ đề nghị không hợp lệ bị từ chối và không thay cấu hình đang dùng. Phiên bản hiện tại không yêu cầu nhớ cấu hình người dùng qua reset/mất nguồn.

Khối điều khiển, đo lường và giao diện lấy nguồn từ `V_protected` qua Internal Control Power Supply, đặt trước công tắc tải. Vì vậy, việc ngắt tải không chủ động cắt nguồn điều khiển; hệ thống tiếp tục báo trạng thái khi nguồn nội bộ còn hoạt động. Điểm lấy mẫu `V_in` trước protection không phải điểm lấy nguồn nuôi MCU.

Ngân sách nguồn phải dành phần tự tiêu thụ của thiết bị trước khi phân bổ dòng cho tải; mức dự phòng cụ thể được xác định khi thiết kế phần cứng.

## 6. Nguyên tắc bảo vệ

- Firmware đánh giá các giá trị đo theo ngưỡng và thời gian cấu hình; cảnh báo khi chưa cần ngắt, ngắt khi đạt điều kiện về mức hoặc thời gian.
- Thấp áp, quá áp và dòng cao có thời gian cho phép riêng, tính theo từng khoảng liên tục và đặt lại khi điều kiện tương ứng không còn. Không mặc định mọi cảnh báo đều có timeout; V_drop chỉ được đánh giá khi đầu ra ON.
- Dòng khởi động và dòng tăng cao trong vận hành dùng chung quy tắc mức dòng–thời gian. Một đợt dòng còn được phép tiếp tục cấp điện vẫn có thể tạo cảnh báo; không miễn ngắt chỉ vì tải đang khởi động.
- Sự cố quá dòng có khả năng gây hư hỏng phải có đường bảo vệ phần cứng, không phụ thuộc hoàn toàn vào firmware và không chờ thời gian cho phép của phần mềm.
- Input Protection bảo vệ đầu vào chung; hành vi đã thống nhất là ngắt nguồn chung khi quá áp đầu vào kéo dài, độc lập với ngưỡng quá áp vận hành của MCU. Bản triển khai ngắt ở khoảng 16 V và chịu quá áp kéo dài không hư hỏng tới 16,7 V (Hardware Specification mục 2).
- Khi MCU mất nguồn, reset hoặc chưa điều khiển hợp lệ, công tắc tải phải mặc định ở trạng thái OFF.
- Trong phiên vận hành, lỗi đã được giữ cần yêu cầu phục hồi thủ công; phục hồi thành công vẫn OFF và cần lệnh ON riêng. Đổi cấu hình trong FAULT không tự xóa lỗi hoặc bật tải.
- Sau reset, không khôi phục fault phần mềm của phiên trước; kiểm tra lại điều kiện hiện tại. Riêng lỗi HW_OCP được firmware lưu bản ghi trong Flash, nên vẫn giữ FAULT qua reset và cả mất nguồn hoàn toàn, tới khi người dùng phục hồi thủ công (Design Specification mục 6.3). Các lỗi khác không được lưu bền vững.
- Hệ thống không giả định nguồn bên ngoài sẽ luôn tự bảo vệ khi quá tải hoặc ngắn mạch.

## 7. Phạm vi ban đầu

| Nội dung | Phạm vi hoặc mục tiêu hiện tại | Trạng thái |
| --- | --- | --- |
| Điện áp nguồn ngoài tại đầu nối vào (`V_in`) | `5–15 V DC` | Đã xác nhận |
| Dòng tải liên tục | `0–1 A` | Mục tiêu thiết kế |
| Dòng tải ngắn hạn | Trên `1 A` đến `2 A`, tối đa `1 s` khi cấu hình cho phép | Mục tiêu thiết kế |
| Tác động bảo vệ quá dòng nhanh HW_OCP | Ngưỡng tác động thực tế `>2 A` và `≤2,5 A` | Giới hạn tác động muộn nhất; thiết kế chọn danh định khoảng `2,25 A`, worst-case `2,13–2,39 A` (Hardware Specification mục 5.9), chưa đo trên mẫu thử |
| Sản phẩm cuối | PCB lắp ráp và kiểm thử được | Đã xác nhận |

Ba profile tải ban đầu đã thống nhất là `RESISTIVE`, `ELECTRONIC` và `FAN`, với tải đại diện lần lượt là tải thuần trở, tải điện tử có tụ đầu vào và quạt DC nhỏ. Các profile tổ chức bộ tham số theo loại tải và dùng chung quy tắc đánh giá; chúng không tạo các ngoại lệ bảo vệ riêng chỉ theo tên profile. Điện trở công suất hoặc thiết bị tải điện tử được dùng để tạo điều kiện kiểm thử có kiểm soát; quạt giúp quan sát dòng khởi động và biến động dòng trong vận hành. Profile `ELECTRONIC` mô tả loại tải cần bảo vệ, không đồng nghĩa phải dùng thiết bị tải điện tử làm tải vận hành.

Động cơ DC hoặc servo chỉ được xem là phép thử mở rộng nếu nằm trong giới hạn của phần cứng. Phiên bản đầu không tự nhận dạng loại tải và không cam kết hỗ trợ mọi tải DC.

## 8. Ngoài phạm vi ban đầu

- làm việc trực tiếp với điện lưới AC;
- tích hợp USB Power Delivery/PPS trên PCB;
- tự nhận dạng nguồn hoặc loại tải;
- sạc pin;
- nguồn điều khiển dự phòng;
- kết nối Bluetooth, Wi-Fi hoặc ứng dụng điện thoại;
- cam kết hỗ trợ tải cảm mạnh hoặc tải có khả năng trả năng lượng lớn về nguồn.

## 9. Những điểm còn mở

Các điểm mở của bản đầu đã được chốt trong đặc tả thành phần: bộ cấu hình mặc định, tham số ba profile, miền và bước chỉnh (Software Specification mục 4.1); màn hình, nút nhấn và đầu nối (Hardware Specification mục 2, 5.14–5.15); ngưỡng HW_OCP danh định (Hardware Specification mục 5.9); ngân sách nguồn nội bộ (Hardware Specification mục 3). Những điểm còn lại:

- kiểm chứng toàn bộ mục tiêu hiệu năng trên mẫu thử, gồm sai số đo, ngưỡng và thời gian ngắt, sụt áp, tự tiêu thụ; hiện chưa có board;
- hiệu chuẩn kênh đo cho từng board;
- miền sự cố chưa đặc tả hết: biên độ và năng lượng xung đầu vào, xung phía tải, dòng sự cố lớn nhất;
- điều kiện lặp lại các đợt dòng ngắn hạn, phụ thuộc giới hạn nhiệt của phần cứng;
- thiết bị kiểm thử, nguồn và tải đại diện cụ thể.

Các chỉ tiêu ngoài miền điện áp đã chọn vẫn là mục tiêu thiết kế, chưa phải kết quả kiểm chứng. Xem Product Requirements v2 và Design Specification để biết các ràng buộc và hành vi cụ thể.
