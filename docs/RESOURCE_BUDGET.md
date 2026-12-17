# Ngân sách tài nguyên

16 kHz PCM16 mono dùng 32.000 byte mỗi giây. Mỗi lượt thu tối đa 30 giây tương ứng 960.000 byte PCM chưa nén. Giới hạn hợp đồng phía backend là giới hạn theo lượt, không dùng làm kích thước bộ đệm trên ESP32. Driver cần truyền theo khung bằng bộ đệm giới hạn. Chọn số khung dựa trên thời gian DMA, jitter và watermark quan sát được.

Hàng đợi audio có bốn mục chờ mỗi mức và một vị trí cho cảnh báo tư thế bị ngắt. Chính sách tải nhận mức từ adapter board, tăng mức ngay và phục hồi sau khoảng ổn định. Ngưỡng board chưa có. Đo heap nội bộ, khối liên tục lớn nhất, PSRAM, DMA, stack, CPU và độ trễ cảm biến/TFT khi chạy baseline và phiên thoại, sau đó mới đặt ngưỡng.
