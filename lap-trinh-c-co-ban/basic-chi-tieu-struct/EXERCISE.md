# Chi tiêu bằng mảng struct

Mở terminal trong thư mục đã giải nén và chạy:

```sh
gcc -std=c17 -Wall -Wextra main.c -o chi-tieu
./chi-tieu
```

Trên Windows PowerShell, chạy `.\chi-tieu.exe`.

## Kiểm tra và mở rộng

- Ghi `An trua` với 50000 đồng và `Di lai` với 20000 đồng. Lệnh tổng phải in `Tong chi: 70000 dong`.
- Thử số âm, số vượt giới hạn 1000000000000 đồng và dòng `50000abc`. Không có khoản nào được thêm.
- Viết hàm tính tổng theo danh mục. Dùng `strcmp` để chọn khoản cần cộng.

Danh sách có tối đa 100 bản ghi và nằm trong bộ nhớ trong lúc chương trình chạy.
