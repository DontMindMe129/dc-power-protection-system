# Hệ thống giám sát và bảo vệ đường nguồn DC

> Trạng thái: đã xong phần lớn Giai đoạn 4 — Thiết kế và triển khai. Schematic rev 1.0 đã xuất file sản xuất; firmware FreeRTOS cho STM32F103 đã viết xong, phần logic có host test chạy trên máy tính. Chưa đặt mạch và chưa có board, nên chưa có phép thử nào trên phần cứng (Giai đoạn 5–6).

Dự án nghiên cứu một thiết bị được mắc giữa nguồn DC bên ngoài và tải DC bên ngoài. Thiết bị giám sát trạng thái điện của đường công suất và có khả năng ngắt tải khi phát hiện điều kiện không an toàn.

Miền điện áp 5–15 V đã được chọn. Các chỉ tiêu hiệu năng còn lại là mục tiêu thiết kế: đã được phân bổ, tính toán và mô phỏng một phần, nhưng chưa có kết quả đo trên mẫu thử.

Tài liệu và mã nguồn:

- [`docs/concept.md`](docs/concept.md): phạm vi và ý tưởng của dự án.
- [`docs/product-requirements.md`](docs/product-requirements.md): yêu cầu sản phẩm phiên bản 2, các tham số cấu hình, mục tiêu hiệu năng và phương pháp kiểm chứng dự kiến.
- [`docs/design-specification.md`](docs/design-specification.md): kiến trúc, trách nhiệm các khối, interface và hành vi giám sát/bảo vệ–phục hồi.
- [`docs/hardware-specification.md`](docs/hardware-specification.md): đặc tả phần cứng v0.3, gồm ngân sách thiết kế và giá trị linh kiện của schematic rev 1.0.
- [`docs/software-specification.md`](docs/software-specification.md): đặc tả firmware v0.2, gồm các giá trị đã chốt khi triển khai.
- [`docs/test-specification.md`](docs/test-specification.md): đặc tả kiểm thử v0.2, bảng đối chiếu yêu cầu, các phép thử, tiêu chí đạt và kết quả host test.
- [`docs/diagrams/system-architecture.drawio`](docs/diagrams/system-architecture.drawio): bản vẽ gốc gồm bảy page (context, block diagram, bốn subsystem và state diagram); SVG tương ứng nằm trong `docs/diagrams/`.
- [`docs/development-process.md`](docs/development-process.md): quy trình phát triển và điều kiện chuyển giai đoạn theo môn học.
- [`hardware/`](hardware/): project KiCad, BOM, danh sách mua hàng và file sản xuất.
- [`firmware/`](firmware/): firmware STM32CubeMX + CMake + FreeRTOS; host test trong `firmware/tests/`.
- [`verification/results/`](verification/results/): bản ghi kiểm chứng đã chọn lọc.
- [`deliverables/report/`](deliverables/report/): báo cáo LaTeX của môn học (đang viết).

Phiên bản tài liệu được sinh trước đây được bảo tồn tại tag `archive/generated-v1`; chỉ dùng làm nguồn tham khảo, không phải thiết kế đã được chấp thuận.
