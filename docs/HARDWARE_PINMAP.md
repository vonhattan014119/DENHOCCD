# Kết nối âm thanh và bảng chân cần xác minh

| Tín hiệu | Hướng | GPIO hoặc điều kiện |
| --- | --- | --- |
| INMP441 SCK, WS | ESP32-S3 → INMP441 | Chờ sơ đồ board, kiểm tra RX I2S và xung đột |
| INMP441 SD | INMP441 → ESP32-S3 | Chờ sơ đồ board, khớp khe trái/phải với chân L/R của module |
| MAX98357A BCLK, LRC | ESP32-S3 → MAX98357A | Chờ sơ đồ board, kiểm tra TX I2S và clock |
| MAX98357A DIN | ESP32-S3 → MAX98357A | Chờ sơ đồ board |
| VDD/VIN, GND, chân cấu hình | Nguồn và cấu hình | Xác minh datasheet, breakout, điện áp và dòng theo từng module. Dùng GND tín hiệu chung. |
| MAX98357A OUT+, OUT− | MAX98357A → loa | Xác minh trở kháng và công suất loa. Đấu loa giữa hai đầu ra vi sai. |

Khi chuyển DFPlayer, trước tiên lập danh mục tệp âm thanh và đối chiếu mã cảnh báo với sự kiện firmware. Chuẩn bị tài nguyên phát ngoại tuyến và kiểm thử trước khi thay dây. Ngắt nguồn và tháo cả hai dây loa khỏi DFPlayer trước khi chuyển loa sang MAX98357A. Tránh nối bất kỳ đầu ra loa vi sai nào với GND hoặc đầu ra module khác.

Trước khi chốt chân, kiểm tra chân strapping, flash/PSRAM và các chân đã dùng bởi TFT, cảm ứng, I²C, UART, PWM và USB. Đo nhiễu khi LED thay đổi PWM, đọc cảm biến trong khi phát/thu, kiểm tra nguồn và chạy ngắt mạng. Bảng này mô tả tín hiệu, GPIO thực tế còn chờ xác minh.
