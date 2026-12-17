# Báo cáo bảo mật

Logic host thu hồi quyền thu khi người dùng tắt Voice AI, phát cảnh báo, mất kết nối hoặc tài nguyên ở mức Critical. Kiểm thử phủ callback cũ và quyền thu/phát bán song công. Adapter mock không mở cổng, không ghi âm ra đĩa, không lưu lịch sử và không yêu cầu khóa.

Các phần chờ kiểm thử tích hợp gồm TLS, xác thực thiết bị, Firebase Rules, phân quyền công cụ, giới hạn yêu cầu theo thiết bị, quản lý khóa, lưu/xóa bản ghi và ký firmware/APK. Trước khi mở HTTP hoặc WebSocket, cần giới hạn kích thước ngay trên transport và kiểm tra quyền trước khi chuyển yêu cầu vào adapter.
