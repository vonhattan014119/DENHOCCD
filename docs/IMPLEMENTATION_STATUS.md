# Tiến độ

| Phạm vi | Trạng thái | Bằng chứng |
| --- | --- | --- |
| Tiếp nhận baseline | Bị chặn | Checkout không có commit, không có ref remote |
| Hàng đợi ưu tiên và kiểm tra tham số | SOFTWARE VERIFIED trên Linux | GCC 14.2.0, bốn nhóm kiểm thử chạy ở cả chế độ thường và ASan/UBSan |
| Firmware, Android, Firebase | Chưa tích hợp | Chờ mã nguồn và cấu hình dự án gốc |
| Microphone, loa, TFT và ngoại tuyến | HARDWARE VALIDATION PENDING | Chưa có bản firmware tích hợp để nạp |
| STT, LLM, TTS tiếng Việt | LIVE AI INTEGRATION PENDING | Chưa kết nối dịch vụ và chưa chọn cấu hình sản xuất |
| Binary, APK và phát hành | Chưa tạo | Chờ baseline và build tích hợp |

Checkpoint gốc cần lịch sử thật. Checkpoint cục bộ cho các tệp độc lập được lưu riêng trong `/workspace/scratch/guardian-voice-core-checkpoint.tar.gz`. Khi có baseline, đối chiếu tài liệu cùng tên trước khi nhập từng tệp. Để rollback phần tích hợp, chuẩn bị feature flag, phiên bản binary/APK đã xác minh và tài nguyên âm thanh tương ứng. Kiểm tra khả năng phục hồi phần cứng và phiên bản dữ liệu trước khi hạ cấp.
