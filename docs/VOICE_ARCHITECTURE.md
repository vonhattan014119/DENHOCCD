# Kiến trúc Voice AI

## Luồng đề xuất

1. Bắt đầu với nhấn để nói, có giới hạn thời lượng, bộ đệm giới hạn và timeout. Tắt microphone sẽ hủy phiên, xóa phần thu chờ và ngừng truyền. Trạng thái dự kiến gồm nghỉ, nghe, xử lý, phát, offline và lỗi.
2. Đưa PCM từ INMP441 qua I2S vào tác vụ âm thanh. Chọn định dạng khung, kích thước DMA và tài nguyên sau khi kiểm tra board, SDK và cấu hình I2S hiện tại.
3. Backend xác thực thiết bị và cung cấp giao diện đổi nhà cung cấp cho phiên âm thanh, STT, phản hồi có cấu trúc và TTS. Giới hạn thời lượng, kích thước, tần suất, phiên và dữ liệu ngữ cảnh. Dùng TLS và giữ khóa nhà cung cấp trên backend.
4. Kiểm tra tên công cụ theo danh sách cho phép trước khi chuyển sang enum. Từ chối dữ liệu ngoài schema, sai kiểu hoặc nằm ngoài phạm vi. Lấy giới hạn từ controller hiện có và chỉ xác nhận dựa trên kết quả thi hành. Với thống kê, kiểm tra quyền truy cập, dùng chung múi giờ và phép tổng hợp của ứng dụng. Báo thiếu dữ liệu khi không có kết quả.
5. Dùng một đường phát cho MAX98357A. Chuẩn bị tài nguyên cảnh báo cục bộ, giữ ánh xạ sự kiện, mức âm lượng và quy tắc giới hạn tần suất hiện có. Khi AI gián đoạn, dùng phiên phát có định danh để bỏ qua frame và sự kiện cũ, tránh phát lại ngoài ý muốn.
6. TFT và Android lấy trạng thái từ thiết bị qua cơ chế hiện hữu đã xác minh. Lịch sử hội thoại cần tùy chọn lưu, định nghĩa thời hạn lưu và cơ chế xóa. So sánh hành vi khi tắt microphone giữa giao diện, thiết bị và backend.

## Mô-đun đã có

`voice-core/audio_queue.hpp` cấp một lượt phát tại một thời điểm, FIFO trong cùng mức. Mỗi mức có bốn vị trí chờ riêng. Khi đầy, bên gọi nhận `Full` và phải áp dụng chính sách giữ hoặc thử lại cảnh báo quan trọng. Driver cần xác nhận đã dừng và xả bộ đệm trước khi chuyển lượt. Cảnh báo tư thế bị ngắt bởi cảnh báo nghiêm trọng sẽ phát lại từ đầu. ID là tham chiếu do bên gọi quản lý. Một tác vụ duy nhất phải điều phối các sự kiện và loại bỏ callback trễ. Trước khi hủy AI cần ngừng luồng backend và phần phát tương ứng.

`voice-core/command_validation.hpp` kiểm tra các lệnh bật/tắt, tự động, độ sáng, lux mục tiêu, âm lượng và đọc trạng thái. Xác thực, phân tích JSON, truy cập Firebase và thực thi thuộc các lớp tích hợp.

## Lựa chọn dịch vụ

| Phương án | Điều cần đo và xác minh |
| --- | --- |
| STT + LLM + TTS | Ưu tiên thử cho giai đoạn đầu vì có thể chọn độc lập từng nhà cung cấp và đo chất lượng tiếng Việt theo từng bước. Cần đo độ trễ cộng dồn và chi phí mỗi lượt. |
| Gemini Live API | Thử cùng bộ mẫu để đo tiếng Việt, độ trễ âm thanh đầu tiên, khả năng ngắt và thời gian sống của phiên. Xác nhận model và vùng triển khai trước khi chọn. |
| Backend tương thích XiaoZhi | Có thể tham khảo cách dùng Opus, WebSocket và MCP. Cần xác nhận dịch vụ, quản lý danh tính thiết bị, điều khoản và chất lượng cho Guardian. |

Đo bản ghi tiếng Việt có sự đồng ý của người nói, ở môi trường yên tĩnh và có tiếng ồn. So sánh độ chính xác lệnh, độ trễ trung vị/p95, khả năng ngắt, chi phí và phục hồi kết nối trước khi chọn dịch vụ.

## Tham khảo upstream

- XiaoZhi mô tả Opus, WebSocket, MQTT + UDP, ESP-SR, MCP và AEC. GitHub nhận diện giấy phép MIT ở cấp repo. Cần kiểm tra riêng model và dependency khi chọn phiên bản. [xiaozhi-esp32](https://github.com/78/xiaozhi-esp32)
- ESP-SR cung cấp AFE, WakeNet, VAD và xử lý nhiễu. Cần đối chiếu SDK, phiên bản model, điều khoản và hỗ trợ từ khóa. [ESP-SR](https://github.com/espressif/esp-sr)
- Nhánh ESP-ADF được đọc yêu cầu ESP-IDF từ 5.5.2. Cần xác nhận tương thích với phiên bản dự án và giấy phép từng thành phần. [ESP-ADF](https://github.com/espressif/esp-adf)
- ESP32-audioI2S công bố GPL-3.0 và yêu cầu PSRAM trên nhánh được đọc. Cần đánh giá phân phối và dung lượng board trước khi chọn. [ESP32-audioI2S](https://github.com/schreibfaul1/ESP32-audioI2S)

Đã đọc README và metadata giấy phép upstream. Chưa chốt phiên bản hay nhập mã, model hoặc dependency bên ngoài.

## Touch-to-Talk bán song công

Phiên chỉ bắt đầu sau thao tác chạm. `voice_session.hpp` là máy trạng thái dùng đồng hồ đơn điệu và token theo pha. Adapter driver phải ngừng capture và báo `CaptureStopped` trước khi xử lý lệnh hoặc cho phát phản hồi. Sau khi audio được dọn và xác nhận bằng `ResourcesReleased`, phiên đợi 300 ms mặc định trước lượt nghe tiếp theo. Thiếu xác nhận dọn tài nguyên sẽ giữ quyền thu/phát ở trạng thái tắt. Nếu dọn tài nguyên bị treo, driver cần báo lỗi và kích hoạt cơ chế khôi phục phù hợp với hệ thống thực.

Audio cảnh báo cục bộ phải lấy quyền phát qua Audio Manager. Adapter đồng bộ tác vụ cần thông báo cảnh báo trước khi bắt đầu phát để hủy phiên đang ghi hoặc ngắt AI và chờ driver xác nhận. Chính sách hiện tại đóng lượt thoại khi có cảnh báo cục bộ. Chạm khi AI đang phát sẽ dừng và dọn luồng, sau đó mở lại microphone trong cùng phiên.

VAD và chuyển đổi INMP441 sang PCM16LE 16 kHz mono thuộc lớp tích hợp. Không dùng wake word, AEC, thu nền hay giảm nhiễu trên ESP32. Các giá trị khởi điểm ở đây chờ xác minh trên thiết bị và không phải số đo thực tế.
