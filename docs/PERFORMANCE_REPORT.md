# Báo cáo hiệu năng

Bản kiểm thử Linux x86-64 dùng GCC 14.2 với `-O2` chạy 30 lần. Mỗi tiến trình chạy tám nhóm kiểm thử, gồm 10.000 lượt hội thoại mô phỏng. Thời gian tường gồm khởi động tiến trình có p50 1,592 ms và p95 2,270 ms. RSS lớn nhất của tiến trình con ghi nhận là 10.240 KiB. ELF kiểm thử có 18.148 byte text, 608 byte data và 280 byte BSS.

Số liệu trên mô tả chương trình kiểm thử host, gồm assertions và harness. Chưa có số liệu CPU, flash, RAM nội bộ, PSRAM, DMA, stack hoặc độ trễ trên ESP32-S3. 10.000 lượt dùng thời gian mô phỏng và chưa thay thế thời gian chạy dài hạn thực tế.
