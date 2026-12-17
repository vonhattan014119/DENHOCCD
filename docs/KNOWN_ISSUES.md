# Các mục còn mở

- Cần repo hoặc bản sao baseline có firmware, Android, Firebase, tài nguyên cảnh báo và cấu hình board. Không có dữ liệu để kết luận lỗi hay khả năng hoạt động của phiên bản cũ.
- Mô-đun Linux chưa nối driver phát, mạng hoặc controller Guardian. Bên tích hợp cần xử lý đầy hàng đợi, vòng đời tài nguyên và sự kiện bất đồng bộ.
- Chờ pinmap, sơ đồ, thông số loa và thử trên thiết bị. Cần kiểm tra mức âm lượng, độ vọng, mất Internet và nhiễu do tải LED.
- Chờ cấu hình nhà cung cấp AI và Firebase đã xác thực. Cần xác nhận quyền dữ liệu, TLS, thời hạn phiên, chính sách lưu và giới hạn chi phí.
- Ngưỡng tài nguyên, độ trễ âm thanh, VAD và thời gian chờ sau tiếng loa cần đo trên board. Chưa có adapter driver để thực hiện các hành động từ máy trạng thái.
