# Guardian ESP32-S3 — firmware gốc

Bản build từ `khaibaobandau.ino` và các header được gửi. Không sửa các tệp mã nguồn đã nhận. File cấu hình cục bộ `CloudConfig.h` dùng giá trị rỗng để tắt Firebase. Firmware vẫn dùng DFPlayer Mini và driver màn hình ILI9341 trong mã gốc. Chưa tích hợp Voice AI và chưa thử trên đèn thật.

## Cấu hình build

| Mục | Giá trị |
| --- | --- |
| Arduino CLI | 1.6.0 |
| Arduino ESP32 core | 3.3.13 |
| Board | ESP32S3 Dev Module |
| Flash | 16 MB, QIO 80 MHz |
| PSRAM | OPI; dự kiến 8 MB theo module N16R8 |
| Phân vùng | `app3M_fat9M_16MB` |

Các commit thư viện nằm trong `libraries.tsv`. Khi build lại, tạo `CloudConfig.h` từ mẫu cục bộ. Không chia sẻ file chứa thông tin đăng nhập Firebase.

## File nạp

- `guardian-esp32s3-firmware.bin` chỉ chứa ứng dụng. Offset ứng dụng đầu tiên của bản build là `0x10000`. Chỉ dùng với bootloader và bảng phân vùng tương thích.
- `guardian-esp32s3-full-flash.bin` là ảnh gộp 16 MB, bắt đầu tại `0x0`, chứa bootloader, phân vùng và ứng dụng. Nạp ảnh này sẽ ghi đè toàn bộ flash, gồm dữ liệu cài đặt và phân vùng dữ liệu. Sao lưu firmware và dữ liệu cũ trước khi dùng.
- Xác nhận module thật là ESP32-S3 N16R8 trước khi nạp. Nếu board, kích cỡ flash, kiểu PSRAM hoặc phân vùng khác, cần build lại đúng cấu hình.
- Xác minh file bằng `sha256sum -c SHA256SUMS.txt` ở thư mục đã giải nén.

## Kết quả xác minh

Build thành công. Sketch dùng 1.140.806 byte trên phân vùng ứng dụng 3 MiB. Biến toàn cục dùng 76.928 byte trong báo cáo build. `esptool image-info` xác nhận ảnh ESP32-S3 và checksum/hash hợp lệ. Kiểm tra ảnh gộp xác nhận bootloader, bảng phân vùng và app nằm đúng offset. Tùy chọn board là QIO 80 MHz; header ảnh dùng DIO theo cấu hình của ESP32 core. Kết quả này chưa xác minh thời gian chạy, nguồn, cảm biến hay kết nối trên phần cứng.
