# Báo cáo kiểm thử

| Vòng | Đã chạy | Kết quả |
| --- | --- | --- |
| Chức năng | 8 nhóm C++, bao gồm 10.000 lượt mô phỏng; 6 kiểm thử Python | PASS |
| Ổn định trên host | ASan/UBSan, timeout, hủy phiên, stale callback, mạng giả lỗi, chính sách phục hồi tải | PASS trong phạm vi host/mock |
| Phân tích | GCC `-fanalyzer`, cảnh báo trình biên dịch là lỗi | PASS |
| Phát hành sản phẩm | Hồi quy Guardian Core, Firebase, board, AI thật, thử tải dài hạn, APK và binary | Chưa chạy |

```sh
bash voice-core/tests/run.sh
VOICE_CORE_SANITIZE=1 bash voice-core/tests/run.sh
PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s voice-backend -v
```

Các tình huống host gồm thứ tự cảnh báo, hàng đợi đầy, ngắt AI, giới hạn lệnh, chờ driver xác nhận dừng microphone, tự mở lượt kế tiếp, timeout, mất mạng và tài nguyên tới mức Critical. Mock backend trả dữ liệu xác định, giới hạn PCM/lịch sử, từ chối đầu ra ngoài hợp đồng và cho phép hủy; không chứng minh chất lượng tiếng Việt.
