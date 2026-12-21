# QUẢN LÝ BÃI ĐỖ XE

**Bài tập lớn cuối kỳ A3 – Lập trình hướng đối tượng (INF211)**

- Trường Đại học Sư phạm Hà Nội 2
- Lớp: K51A CNTT
- Nhóm thực hiện: Nhóm 6
- Chủ đề 6: Quản lý bãi đỗ xe
- Ngôn ngữ: C++17
- Repository: [A3-QuanLyBaiDoXe](https://github.com/phithiminhhien/A3-QuanLyBaiDoXe)

## 1. Giới thiệu đề tài

Chương trình mô phỏng hoạt động quản lý bãi đỗ xe của một tòa nhà, hỗ trợ xe máy, xe đạp điện và ô tô. Hệ thống quản lý việc cấp vé, kiểm tra chỗ trống, tính phí gửi xe, đăng ký vé tháng và thống kê doanh thu.

Đề tài vận dụng các kiến thức lập trình hướng đối tượng trong C++ để tổ chức mã nguồn thành các lớp có trách nhiệm riêng, thuận tiện cho việc bảo trì và mở rộng.

## 2. Thành viên và phân công

| Thành viên | Module phụ trách theo kế hoạch |
| --- | --- |
| Phí Thị Minh Hiền (nhóm trưởng) | BaiXe, menu, tích hợp mã nguồn và GitHub |
| Hoàng Thảo Vân | PhuongTien, Factory, ThoiDiem |
| Nguyễn Phương Anh | Ve, VeLuot, VeThang |
| Nguyễn Phương Linh | BangGia, Strategy |
| Nguyễn Thị Nhài | ChoDo, thống kê |

## 3. Chức năng chương trình

| Lựa chọn | Chức năng | Mô tả |
| --- | --- | --- |
| 1 | Xe vào bãi | Nhập loại xe, biển số giả, thời điểm vào; kiểm tra chỗ trống và cấp mã vé. |
| 2 | Xe ra và tính phí | Nhập mã vé và thời điểm ra; tính phí, in hóa đơn và giải phóng chỗ đỗ. |
| 3 | Đăng ký vé tháng | Đăng ký theo biển số giả, loại xe và ngày bắt đầu. |
| 4 | Xem sơ đồ chỗ đỗ | Hiển thị trạng thái các ô đỗ. |
| 5 | Đổi bảng giá | Chọn cách tính theo giờ, theo lượt cố định hoặc bậc thang. |
| 6 | Thống kê doanh thu | Xem doanh thu theo ngày và mức sử dụng theo giờ từ lịch sử lượt gửi đã hoàn tất. |
| 0 | Thoát | Kết thúc chương trình. |

## 4. Quy tắc nghiệp vụ

- Bãi xe mô phỏng gồm 5 ô đỗ; xe máy và xe đạp điện chiếm 1 ô, ô tô chiếm 4 ô.
- Bảng giá ban đầu là 5.000 đồng/giờ/ô. Số giờ tính phí được làm tròn lên, tối thiểu 1 giờ.
- Bảng giá theo lượt tính bằng đơn giá lượt nhân số ô chiếm dụng.
- Bảng giá bậc thang tính bằng (giá giờ đầu + số giờ tiếp theo nhân giá giờ tiếp) nhân số ô chiếm dụng.
- Vé lượt giữ bảng giá tại thời điểm xe vào.
- Vé tháng có phí đăng ký 200.000 đồng, hết hạn vào cuối tháng mô phỏng; lượt gửi hợp lệ bằng vé tháng không thu thêm phí khi xe ra.
- Khi khởi động, người dùng nhập tháng (1–12) và năm (1900–2026). Thời điểm gửi xe được nhập trong tháng đã chọn.
- Dữ liệu được lưu trong bộ nhớ trong phiên chạy, không sử dụng cơ sở dữ liệu.

## 5. Cấu trúc mã nguồn

```text
QuanLyBaiXe_Moi/
├── include/
│   ├── BaiXe.h
│   ├── BangGia.h
│   ├── ChoDo.h
│   ├── PhuongTien.h
│   ├── ThoiDiem.h
│   └── Ve.h
├── src/
│   ├── BaiXe.cpp
│   ├── BangGia.cpp
│   ├── ChoDo.cpp
│   ├── PhuongTien.cpp
│   ├── ThoiDiem.cpp
│   └── Ve.cpp
├── main.cpp
├── QuanLyBaiXe.dev
├── README.md
└── AI_LOG.md
```

Cây thư mục minh họa cách tổ chức mã nguồn trong bản ZIP và vị trí đặt hai tệp tài liệu khi đưa lên GitHub. Các tệp `.o`, `.gch`, `.layout` và Makefile sinh tự động không được liệt kê.

| Module | Vai trò |
| --- | --- |
| PhuongTien | Quản lý phương tiện và kích thước chiếm chỗ; Factory tạo đối tượng xe. |
| Ve | Quản lý vé lượt và vé tháng. |
| BangGia | Cung cấp các chiến lược tính phí. |
| ChoDo | Quản lý trạng thái ô đỗ. |
| ThoiDiem | Biểu diễn và xử lý thời điểm gửi xe. |
| BaiXe | Điều phối xe vào, xe ra, vé, chỗ đỗ và thống kê. |
| main.cpp | Nhập dữ liệu, hiển thị menu và gọi các chức năng. |

## 6. Kiến thức C++ được áp dụng

- Đóng gói: quản lý thuộc tính bằng `private`, `protected` và các phương thức truy cập.
- Trừu tượng: các lớp cơ sở `PhuongTien`, `Ve`, `BangGia` có hàm ảo thuần túy.
- Kế thừa: xây dựng các lớp phương tiện, vé và bảng giá từ lớp cơ sở.
- Đa hình: gọi các phương thức ảo như `tinhPhi()` và `kichThuocChiem()` theo đối tượng thực tế.
- Strategy: thay đổi phương pháp tính phí trong khi chương trình hoạt động.
- Factory: tập trung việc tạo phương tiện trong `PhuongTienFactory`.
- Quản lý bộ nhớ: sử dụng `vector`, `unique_ptr`, `shared_ptr` và hàm hủy ảo.
- Chồng toán tử: xử lý phép trừ và so sánh thời điểm trong lớp `ThoiDiem`.
- Tách phần khai báo `.h` và phần định nghĩa `.cpp`.

## 7. Hướng dẫn biên dịch và chạy

### 7.1. Yêu cầu môi trường

- Windows và Dev-C++ có trình biên dịch hỗ trợ C++17 (ví dụ TDM-GCC 9.2.0), hoặc môi trường có `g++` hỗ trợ C++17.
- Không cần thư viện bên ngoài hoặc cơ sở dữ liệu.
- Giữ nguyên cấu trúc thư mục `include/` và `src/`.

### 7.2. Chạy bằng Dev-C++

1. Tải mã nguồn từ GitHub bằng **Code → Download ZIP**, sau đó giải nén.
2. Mở thư mục chứa `QuanLyBaiXe.dev`, mở tệp dự án này bằng Dev-C++.
3. Vào **Tools → Compiler Options**, chọn bộ biên dịch hỗ trợ C++17. Bật tùy chọn thêm lệnh cho compiler và nhập `-std=c++17`. Kiểm tra cả thiết lập compiler của project nếu có ghi đè.
4. Kiểm tra project có `main.cpp` và đủ 6 tệp `.cpp` trong `src/`.
5. Chọn **Execute → Rebuild All** để biên dịch lại toàn bộ dự án, sau đó chọn **Run** (hoặc **Compile & Run**).
6. Nhập tháng, năm và lựa chọn chức năng trong cửa sổ console.

Nếu gặp lỗi đường dẫn GCC cũ trong `Makefile.win`, hãy chọn lại bộ compiler và tạo lại Makefile bằng Dev-C++. Nếu cần, xóa các tệp biên dịch trung gian `.o`, `.gch` rồi biên dịch lại; không xóa mã nguồn `.h` hoặc `.cpp`.

### 7.3. Chạy bằng g++

Mở terminal tại thư mục chứa `main.cpp`. Kiểm tra compiler:

```bash
g++ --version
```

Trên Windows (PowerShell hoặc CMD), biên dịch:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp src/BaiXe.cpp src/BangGia.cpp src/ChoDo.cpp src/PhuongTien.cpp src/ThoiDiem.cpp src/Ve.cpp -o QuanLyBaiXe.exe
```

Chạy trong PowerShell:

```powershell
.\QuanLyBaiXe.exe
```

Trên Linux/macOS có g++ hỗ trợ C++17:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp src/*.cpp -o QuanLyBaiXe
./QuanLyBaiXe
```

## 8. Dữ liệu chạy thử

Ví dụ dưới đây dùng một phiên chạy mới, bảng giá mặc định và biển số giả.

| Bước | Dữ liệu nhập |
| --- | --- |
| Thiết lập thời gian | Tháng 12, năm 2026 |
| Xe vào | Chọn 1; loại xe 1 (xe máy); biển số DEMO01; ngày 15, giờ 8, phút 0 |
| Xe ra | Chọn 2; mã vé V001; ngày 15, giờ 9, phút 1 |
| Thoát | Chọn 0 |

Kết quả kiểm tra trên mã nguồn ZIP: thời gian gửi 1 giờ 1 phút, phí 10.000 đồng, xe ra khỏi bãi thành công. Mã vé V001 áp dụng cho lượt đầu tiên trong phiên chạy mới.

## 9. Quản lý mã nguồn và sử dụng AI

Nhóm tổ chức công việc trên GitHub theo các nhánh chức năng, kiểm tra và tích hợp mã nguồn vào nhánh `main`. Các nhánh được lập theo kế hoạch gồm `feature/baixe`, `feature/banggia`, `feature/chodo-thongke`, `feature/phuongtien` và `feature/ve`.

Nhóm sử dụng ChatGPT để tìm hiểu kiến thức, giải thích mã nguồn và Gemini để kiểm tra, đối chiếu kết quả. Các thành viên đọc hiểu, chỉnh sửa và kiểm chứng những nội dung tham khảo bằng cách chạy thử chương trình và đối chiếu yêu cầu bài toán.

Chi tiết xem [AI_LOG.md](AI_LOG.md).
