# Guardian 2.0

Đây là dự án nâng cấp đèn học Guardian hiện có. Đọc [tổng quan](docs/PROJECT_OVERVIEW.md), [tiến độ](docs/IMPLEMENTATION_STATUS.md) và [bài kiểm thử](docs/TEST_MATRIX.md) trước khi sửa.

- Bắt đầu từ firmware, Android Java, cấu hình Firebase và lịch sử Git gốc khi người dùng cung cấp. Kiểm tra các thay đổi hiện hữu và tạo checkpoint từ baseline thật. Trong cloud, dùng checkout có sẵn. Chỉ tạo worktree khi được yêu cầu.
- Giữ framework, luồng điều khiển đèn, cảm biến, watchdog, UI, schema Firebase và dữ liệu người dùng. Voice AI phải có thể tắt và tháo riêng.
- Mọi lệnh AI đi qua xác thực, kiểm tra quyền thiết bị, kiểm tra tham số và controller hiện có. Khóa dịch vụ chỉ ở backend. Tắt microphone phải ngừng cả thu và gửi dữ liệu.
- Tách việc thu, phát và truy cập mạng khỏi vòng lặp cảm biến và giao diện. Ưu tiên cảnh báo ngoại tuyến hơn phản hồi AI.
- Build và kiểm thử sau từng mốc tích hợp. Ghi rõ phần mềm đã chạy, phần cứng chưa thử và dịch vụ chưa kết nối. Không suy ra GPIO, bộ nhớ hoặc số liệu học tập từ mô tả.
- Chạy kiểm thử mô-đun độc lập bằng `bash voice-core/tests/run.sh`. Đây là kiểm thử Linux cho C++17, chưa phải firmware.
- Voice AI chỉ bắt đầu bằng Touch-to-Talk. Sau khi driver xác nhận loa đã dừng và hết thời gian chờ, phiên đang mở có thể tự nghe câu hỏi tiếp theo. Không tích hợp wake word, thu nền, AEC hoặc giảm nhiễu trực tiếp trên ESP32.
- Chạy hợp đồng backend bằng `PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s voice-backend -v`. Xem [kiến trúc](docs/SYSTEM_ARCHITECTURE.md) và [báo cáo](docs/TEST_REPORT.md) để phân biệt các mức xác minh.
