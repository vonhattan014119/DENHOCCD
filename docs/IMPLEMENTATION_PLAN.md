# Kế hoạch triển khai

1. Tiếp nhận checkout có firmware, Android, Firebase, tài nguyên DFPlayer và lịch sử. Ghi baseline build, lỗi sẵn có, cấu hình board và checkpoint, bảo toàn thay đổi cục bộ.
2. Chốt pinmap và bộ nhớ từ board và cấu hình build. Tích hợp audio task, I2S và DMA. Đánh giá C++17 theo framework hiện có và chuyển các cảnh báo sang tài nguyên ngoại tuyến. Kiểm thử cơ chế ngắt âm trên thiết bị.
3. Tích hợp nhấn để nói, VAD, xử lý phiên và tắt microphone. Kết nối STT tiếng Việt và đưa công cụ qua lớp kiểm tra tới controller hiện có. Kiểm tra phản hồi thi hành và giới hạn.
4. Thử các backend trên cùng dữ liệu mẫu, nối TTS, ngữ cảnh ngắn hạn và truy vấn dữ liệu học bằng quyền đọc phù hợp. Thử lỗi mạng, kết nối lại, hủy phiên và từ chối dữ liệu sai schema.
5. Tích hợp TFT và Android theo thiết kế hiện có, xác minh quyền riêng tư và đồng bộ. Đo thời gian giữa hai lượt nói và xác nhận microphone dừng trong suốt thời gian loa phát.
6. Chạy ba vòng chức năng, ổn định và bảo mật/phát hành. Lưu log build, checkpoint, hướng dẫn rollback và tạo binary/APK khi baseline và toolchain sẵn sàng.
