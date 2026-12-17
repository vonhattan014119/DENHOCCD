# Kiểm tra an toàn phần cứng trước thử nghiệm

- Đối chiếu sơ đồ board, phiên bản module và [bảng tín hiệu](HARDWARE_PINMAP.md). Xác nhận điện áp, dòng nguồn, PWM, chân boot và I2S.
- Ngắt nguồn trước khi tháo dây DFPlayer. Chỉ kết nối loa với một bộ khuếch đại. Xác nhận điện áp, trở kháng và công suất loa theo tài liệu phần cứng.
- Đo sụt áp và ripple khi tăng PWM LED, lúc loa phát cảnh báo và khi Wi-Fi truyền. Kiểm tra reset và nhiệt độ sau khi hệ thống ổn định ở tải đại diện.
- Thử mất Internet, ngắt microphone và xung đột cảnh báo. Kiểm tra watchdog, reset reason, firmware rollback và cảnh báo ngoại tuyến.

Các bước này chờ xác nhận trên đèn thật bằng công cụ đo phù hợp.
