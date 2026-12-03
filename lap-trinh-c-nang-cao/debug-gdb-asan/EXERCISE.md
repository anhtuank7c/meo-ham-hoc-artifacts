# Gỡ lỗi với GDB và sanitizer

Giải nén ZIP rồi mở terminal trong thư mục `debug-gdb-asan`. Các lệnh dưới dùng Linux hoặc WSL có `gcc` và `gdb`. Ví dụ được kiểm tra trên Debian 12 x86-64. Địa chỉ và chi tiết trình bày trong báo cáo có thể khác giữa các bản build.

## Gỡ lỗi tính tổng

```sh
gcc -std=c17 -g -O0 -Wall -Wextra tong-sai.c -o tong-sai
./tong-sai
gdb ./tong-sai
```

Chương trình in `Tong: -1`, trong khi kết quả cần có là 5. Tại dấu nhắc GDB, gõ mỗi dòng một lệnh:

```text
break main
run
step
print a
print b
next
print ket_qua
backtrace
continue
quit
```

- Tại đầu `tong`, `a` bằng 2 và `b` bằng 3. Sau `next`, `ket_qua` bằng -1.
- `backtrace` hiện `tong` ở khung 0 và `main` ở khung 1.
- Mở phiên mới và thay `step` ở dòng gọi `tong` bằng `next` để xem sự khác nhau.
- Sửa phép trừ thành phép cộng, biên dịch lại rồi xác nhận `Tong: 5`.

## Đọc báo cáo ASan và UBSan

```sh
gcc -std=c17 -g -O0 -Wall -Wextra -fsanitize=address -fno-omit-frame-pointer -no-pie vuot-bien.c -o vuot-bien
./vuot-bien
```

Lệnh ASan dùng `-no-pie` để tránh lỗi khởi động đã gặp trong môi trường Debian dùng để kiểm tra lab.

ASan dự kiến báo `stack-buffer-overflow` khi `diem_tai(3)` đọc quá mảng ba phần tử. Tìm dòng báo loại lỗi và hai khung đầu `diem_tai`, `main`. Đổi chỉ số thành 2, biên dịch lại với ASan và kiểm tra kết quả 9.

```sh
gcc -std=c17 -g -O0 -Wall -Wextra -fsanitize=undefined -fno-sanitize-recover=undefined chia-cho-khong.c -o chia-cho-khong
./chia-cho-khong
```

UBSan dự kiến báo `runtime error: division by zero` ở phép chia. Đổi mẫu số thành 2 rồi biên dịch lại và kiểm tra kết quả 5.

Trên macOS có bộ công cụ dòng lệnh của Xcode, có thể biên dịch `tong-sai.c` với `clang` rồi mở `lldb ./tong-sai`. Dùng `breakpoint set --name main`, `run`, `step`, `next`, `frame variable` và `thread backtrace`. Quy trình macOS là phần tham khảo.
