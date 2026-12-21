# Báo cáo BTL Thiết kế Hệ thống Nhúng — Hệ thống giám sát và bảo vệ đường nguồn DC

## Yêu cầu
- Báo cáo bài tập lớn, tiếng Việt, LaTeX (XeLaTeX qua latexmk, file phụ và PDF trong `build/`).
- Mẫu: chỉ có trang bìa (ảnh mẫu bìa luận văn BK: khung đôi, logo BK, tên trường/khoa, ngày tháng ngoài khung). Khoa: Khoa Điện – Điện tử. Phần nội dung bên trong do Claude tự chọn cách trình bày.
- Số thập phân: dấu phẩy, theo bộ tài liệu `docs/`.
- Yêu cầu BTL theo slide Chương 0 (bản 2023): báo cáo viết theo quy trình thiết kế hệ thống nhúng của môn (điểm dựa vào việc áp dụng quy trình); mô phỏng bằng Proteus; có prototype; chấm cả teamwork. Slide ghi "Report in MS Word": chưa xác nhận với GVHD việc nộp PDF từ LaTeX.
- Khung báo cáo bám slide Chương 2–3, 5 (`C:\Users\minhn\OneDrive\Documents\HCMUT-Slides\embedded-system-design`): requirements form (name … certification), kiểm tra tính hợp lệ yêu cầu, design issues, system partitioning HW/SW/Interface, team contract và kế hoạch, chọn MCU, khuôn từng khối (chức năng → yêu cầu → thiết kế → bảng linh kiện), lưu đồ đúng ký hiệu của slide.

- Xuất Word (nếu GVHD yêu cầu): LaTeX vẫn là bản gốc. Biên dịch PDF trước, rồi chạy `python tools/to_docx.py` (thêm `--pdf` để xuất thêm bản PDF từ Word cho dễ xem), kết quả ở `build/docx/bao-cao.docx`. Cần pandoc; có Word thì script tự chỉnh độ rộng cột bảng. Bìa, mục lục, danh mục hình và bảng làm tay trong Word.

## Nội dung
- Nguồn: `docs/*.md` (PR, Design, HW, SW, Test Spec), `docs/diagrams/`, `hardware/`, `firmware/`.
- Báo cáo trả lời: yêu cầu là gì → thiết kế thế nào, vì sao → chứng minh ra sao → đạt tới đâu. Không đưa lịch sử thay đổi, link mua hàng, quy trình git, banner trạng thái vào báo cáo.
- Giữ mã PR/FR/UC/TS để truy vết (BTL chấm theo Product Requirements).

## Ghi chú
- Chưa có board, chưa chạy thử phần cứng: chương kiểm chứng chỉ có mô phỏng, host test và kế hoạch thử.
- Chưa quyết định có mô phỏng Proteus hay không (môn yêu cầu mô phỏng; nhóm đang dùng ngspice).
- Hạn nộp: chưa biết.
