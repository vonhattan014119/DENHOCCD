# Hướng dẫn rollback

Checkpoint trước thay đổi là commit `0b76293` trên nhánh `guardian-voice-core`. Có thể lấy lại bản kiểm chứng cũ bằng checkout của commit này. Với nhánh đã chia sẻ, dùng revert commit tương ứng và chạy lại kiểm thử.

Khi giao tiếp firmware thật, cờ Voice AI phải mặc định an toàn và có thể tắt. Cần lưu firmware, APK, bản đồ tài nguyên cảnh báo cục bộ và cấu hình tương thích đã biết trước khi nâng cấp. Kiểm tra schema và thay đổi dây loa trước khi rollback.
