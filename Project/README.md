## Quản lý sinh viên bằng C

Project mẫu đơn giản cho sinh viên năm nhất, chạy trên console.

### Chức năng
- Thêm sinh viên
- Hiển thị danh sách sinh viên
- Tìm kiếm sinh viên theo MSSV
- Cập nhật thông tin sinh viên
- Xóa sinh viên
- Lưu danh sách ra file và đọc từ file

### Cấu trúc
- `main.c`: hàm `main`, menu chương trình.
- `student.h`: khai báo struct và prototype hàm liên quan đến sinh viên.
- `student.c`: hiện thực các hàm thao tác với danh sách sinh viên.

### Biên dịch (Linux / MinGW / WSL)

```bash
gcc main.c student.c -o student_manager
./student_manager
```

Trên Windows, nếu dùng Code::Blocks / Dev-C++ / VS Code với MinGW, hãy tạo project C mới rồi thêm 2 file `main.c` và `student.c` vào project.


