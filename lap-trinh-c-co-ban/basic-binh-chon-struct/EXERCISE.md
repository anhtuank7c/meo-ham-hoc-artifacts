# Bình chọn bằng mảng struct

Mở terminal trong thư mục đã giải nén và chạy:

```sh
gcc -std=c17 -Wall -Wextra main.c -o binh-chon
./binh-chon
```

Trên Windows PowerShell, chạy `.\binh-chon.exe`.

## Kiểm tra và mở rộng

- Thêm `Lan` và `Minh`, bỏ hai phiếu cho Minh và một phiếu cho Lan. Kết quả phải in `Dan dau: Minh (2 phieu)`.
- Xem kết quả khi chưa có phiếu. Nếu hai ứng viên bằng phiếu và có ít nhất một phiếu, bản mẫu hiển thị ứng viên được thêm trước.
- Sửa hàm in để liệt kê tất cả ứng viên đồng dẫn đầu.

Danh sách có tối đa 100 bản ghi và nằm trong bộ nhớ trong lúc chương trình chạy.
