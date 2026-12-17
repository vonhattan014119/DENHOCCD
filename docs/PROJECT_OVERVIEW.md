# Tổng quan Guardian 2.0

Guardian là đèn học thông minh dự kiến nâng cấp thành trợ lý giọng nói tiếng Việt. Đặc tả mô tả ESP32-S3 điều khiển LED PWM, BH1750 đo lux, TOF400C/VL53L1X đo khoảng cách, LD2410C phát hiện hiện diện, ST7789/XPT2046 hiển thị và cảm ứng, DFPlayer Mini phát cảnh báo. Android Java điều khiển và thống kê học tập qua Firebase.

Các chức năng mô tả gồm bật/tắt đèn, điều chỉnh thủ công hoặc tự động, theo dõi tư thế và thời gian học, mục tiêu, thông báo, Today/Week/Month, Timeline và Insight. Cần đối chiếu từng chức năng với mã nguồn và kiểm thử baseline trước khi đưa vào danh sách chức năng đã xác minh.

Phạm vi nâng cấp gồm INMP441, MAX98357A, âm thanh ngoại tuyến, nhấn để nói, STT tiếng Việt, điều khiển có cấu trúc, TTS, hội thoại nhiều lượt, truy vấn dữ liệu thật, TFT và Android. Đặc tả hiện tại chỉ dùng Touch-to-Talk bán song công. Loại trừ wake word, thu liên tục, AEC và giảm nhiễu trên ESP32.

Checkout `vonhattan014119/DENHOCCD` ban đầu chưa có commit. Remote không trả về ref và truy vấn `refs/heads/main` trả mã 2. Những tệp hiện tại do phiên tiếp nhận tạo thành mô-đun C++17 độc lập và tài liệu. Hiện nhánh `main` có README, còn nhánh `guardian-voice-core` chứa mô-đun và adapter Python. Cần tiếp nhận firmware, Android, Firebase và tài nguyên cảnh báo gốc trước khi ghép mô-đun.
