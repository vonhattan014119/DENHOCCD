# Kiến trúc hệ thống

| Thành phần | Trách nhiệm |
| --- | --- |
| Guardian Core hiện có | Điều khiển đèn, cảm biến, cảnh báo, dữ liệu học và watchdog |
| Voice Engine | Phân quyền thu/phát, trạng thái hội thoại, kiểm tra lệnh và phục hồi khi thiếu tài nguyên |
| Firebase và Android hiện có | Danh tính, quyền truy cập, đồng bộ và giao diện hiện tại |
| Voice Backend | Xác thực thiết bị, kiểm tra quyền, chọn nhà cung cấp, STT/LLM/TTS và giới hạn phiên |

Lớp tích hợp trong tương lai dùng một chủ sở hữu để tuần tự hóa thao tác TFT, cảnh báo, callback driver, tải hệ thống và sự kiện backend. Callback phải chuyển token pha vào cùng hàng đợi sự kiện. Giữ thao tác mạng và giải mã bên ngoài các vòng điều khiển cảm biến. [Kiến trúc Voice AI](VOICE_ARCHITECTURE.md)
