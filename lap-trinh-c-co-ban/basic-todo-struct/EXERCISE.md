# Todo bằng mảng struct

Mở terminal trong thư mục đã giải nén và chạy:

```sh
gcc -std=c17 -Wall -Wextra main.c -o todo
./todo
```

Trên Windows PowerShell, chạy `.\todo.exe`.

## Kiểm tra và mở rộng

- Thêm `Hoc C`, thêm `Di cho`, đánh dấu việc số 1 rồi in danh sách. Hai dòng phải có `[x] Hoc C` và `[ ] Di cho` theo thứ tự.
- Thử đánh dấu số 0 hoặc số lớn hơn số việc hiện có. Danh sách giữ nguyên.
- Mở rộng `TrangThai` với trạng thái `DANG_LAM`, thêm một lệnh chuyển trạng thái và cập nhật hàm in.

Danh sách có tối đa 100 bản ghi và nằm trong bộ nhớ trong lúc chương trình chạy.
