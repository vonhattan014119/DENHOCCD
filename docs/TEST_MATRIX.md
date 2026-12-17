# Ma trận kiểm thử

| Vòng | Kiểm tra | Kết quả |
| --- | --- | --- |
| 1 | Thứ tự năm mức, FIFO, từ chối mức không hợp lệ và một lượt phát tại một thời điểm | PASS trên Linux |
| 1 | AI bị ngắt bởi cảnh báo tư thế, cảnh báo nghiêm trọng còn chỗ khi đầy hàng đợi khác, phát lại cảnh báo tư thế | PASS trên Linux |
| 1 | Hủy phản hồi AI đang phát và còn chờ | PASS trên Linux |
| 1 | Biên lệnh, giá trị thiếu/thừa, enum không hợp lệ | PASS trên Linux |
| 1 | Hồi quy đèn, cảm biến, Firebase, Android, playback ngoại tuyến, STT/TTS và truy vấn dữ liệu thật | Chưa chạy |
| 2 | AddressSanitizer và UndefinedBehaviorSanitizer | PASS trên Linux với bốn nhóm trên |
| 2 | DMA, FreeRTOS, watchdog, CPU, bộ nhớ, độ trễ và chạy liên tục | Chưa chạy trên ESP32-S3 |
| 3 | Kiểm tra lệnh có cấu trúc và quét mẫu khóa trong tệp mới | Đã chạy trên workspace, trong phạm vi mô-đun |
| 3 | TLS, quyền Firebase, bảo vệ dữ liệu âm thanh, kiểm tra dependency, ký APK và firmware | Chưa chạy |
| 1 | Touch-to-Talk nhiều lượt, ngắt AI, quyền microphone, timeout, callback cũ và tải cao | PASS trên Linux |
| 1 | Adapter backend, lỗi provider, hủy, timeout và giới hạn dữ liệu | 6 PASS với mock |
| 2 | 10.000 lượt có clock mô phỏng, bản thường và ASan/UBSan | PASS trên Linux |
| 3 | Phân tích tĩnh GCC `-fanalyzer` | PASS trên Linux |

Chạy lại bằng `bash voice-core/tests/run.sh` và `VOICE_CORE_SANITIZE=1 bash voice-core/tests/run.sh`. Mỗi lệnh chạy tám nhóm sau khi bổ sung test điều phối. Cần đo trên thiết bị trước khi lập báo cáo hiệu năng sản phẩm. Ghi heap tối thiểu, đỉnh PSRAM, stack còn lại từng task, lỗi DMA, độ trễ từng giai đoạn, thời gian phục hồi và reset watchdog.
