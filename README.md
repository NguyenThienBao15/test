# Đồ án cuối kỳ COMP101704 – Đề tài 1: Quản lý thư viện

Chương trình console C++17 quản lý thư viện đại học: tài liệu, bạn đọc, phiếu mượn, kiểm tra quy định khi mượn,
tính phí trễ hạn, lưu/nạp dữ liệu từ file văn bản và lập báo cáo thống kê.
Nhóm chọn **biến thể C (tài liệu số – EBook)** và **biến thể E (nhiều chi nhánh)**.

## 1. Biên dịch và chạy

Yêu cầu: `g++` hỗ trợ C++17 (khuyến nghị g++ 9 trở lên) và `make`.

```
make                 # biên dịch chương trình chính -> ./library_demo
make run             # chạy với dữ liệu mẫu trong data/
make demo            # chạy kịch bản demo có sẵn (demo/kich-ban-demo.txt)
make test-all        # biên dịch và chạy toàn bộ 10 chương trình kiểm thử (chạy từ thư mục gốc)
make asan            # chạy mọi test + chương trình với AddressSanitizer/UBSan, ghi docs/kiem-tra-ro-ri.txt
make clean
```

Khi khởi động chương trình hỏi **ngày hiện hành** (dd/mm/yyyy), không đọc đồng hồ hệ thống.
Ngày dùng cho mọi phép kiểm tra thẻ hết hạn, phiếu quá hạn và tính phí. Dữ liệu mẫu được thiết kế cho ngày **28/11/2026**.
Có thể truyền thư mục dữ liệu làm tham số: `./library_demo data`; hoặc nạp trong menu (mục 1).

## 2. Cấu trúc thư mục

| Thư mục/file | Nội dung |
|---|---|
| `src/` | Mã nguồn `.h/.cpp` |
| `data/` | Bộ dữ liệu mẫu: 22 tài liệu (đủ 5 loại + EBook), 10 bạn đọc (đủ 3 loại), 30 phiếu, 3 chi nhánh |
| `data_corrupt/` | Bộ dữ liệu hỏng: 23 lỗi đủ các kiểu mà đề liệt kê (xem mục 6) |
| `tests/` | Chương trình kiểm thử từng module (dùng `assert`); `tests/optional/` là test cũ của M4/M5 |
| `demo/` | Kịch bản demo: đầu vào gõ sẵn cho menu |
| `scripts/asan.sh` | Chạy kiểm tra rò rỉ bộ nhớ |
| `docs/` | `kiem-tra-ro-ri.txt` (kết quả sanitizer), `thay-doi-so-voi-ban-goc.patch` |

## 3. Menu

1 Nạp/lưu dữ liệu · 2 Tài liệu và bạn đọc (thêm, xoá, xem) · 3 Tìm tài liệu (mã, tiêu đề, tác giả) · 4 Mượn · 5 Trả ·
6 Phiếu quá hạn · 7 Thống kê (top 5, phí theo tháng, đang mượn theo bạn đọc, EBook, chi nhánh) ·
8 Chi nhánh (tồn kho, chuyển bản, thêm chi nhánh) · 9 Đổi ngày hiện hành · 0 Thoát.

Thêm tài liệu/bạn đọc: gõ một dòng đúng định dạng file; dòng đó đi qua `parseDocument`/`parseReader` nên
Menu không biết lớp dẫn xuất nào. Menu và báo cáo thống kê được trình bày trong bảng có viền; các chỉ số quan trọng
được tô màu trên console. Menu thống kê chỉ in một lần khi mở, sau mỗi báo cáo có thể chọn tiếp mà không lặp lại bảng menu.
Console dùng chữ không dấu vì `setw` đếm byte.

## 4. Thiết kế

- **Cây Document (3 tầng):** `Document` ← `Book` ← `Textbook`, `ReferenceBook`; `Document` ← `Magazine`, `Thesis`, `EBook`.
- **Cây Reader:** `Reader` ← `Student`, `Lecturer`, `Guest`. Mỗi Reader giữ `const FinePolicy*` (kết hợp, không sở hữu).
- **Giao diện `FinePolicy`:** `PerDayFine`, `ProgressiveFine`, `NoFine`. `Library` sở hữu ba đối tượng này.
- **`Repository<T>`:** template tự viết, sở hữu đối tượng, cấm sao chép; dùng cho cả Document và Reader.
- **`Date`:** bất biến, luôn hợp lệ, nạp chồng `< == <= - + << >>`. **`Loan`:** con trỏ không sở hữu tới Reader/Document.
- **`Library`:** sở hữu hai Repository, các Loan, các Branch và ba chính sách phạt; cài đặt quy tắc mục 2 của đề; nạp/lưu.
- **`FactoryFunctions`:** `parseDocument`, `parseReader`, `parseLoan` – nơi duy nhất biết mọi lớp dẫn xuất.
- **`Report`**, **`Menu`**: thống kê và giao diện; Menu không chứa quy tắc nghiệp vụ.

### Biến thể C – Tài liệu số
`EBook : Document` không có số bản vật lý mà có số người đọc cùng lúc tối đa; hết hạn thì `Library::expireDigitalLoans`
tự thu hồi phiếu (đánh dấu `expired`, không phạt). Thống kê: số lượt đọc, đang đọc, bị thu hồi, tỷ lệ sử dụng.

### Biến thể E – Nhiều chi nhánh
`Branch` giữ tồn kho từng tài liệu. Mượn ở chi nhánh này, trả ở chi nhánh khác; `Library::transferCopies` chuyển bản giữa
các chi nhánh. Số bản còn của tài liệu = tổng tồn các chi nhánh. Thống kê: tồn kho, số phiếu mượn/trả tại mỗi chi nhánh,
số phiếu trả khác chi nhánh mượn.

## 5. Định dạng file (UTF-8, trường cách nhau bởi `;`, dòng trống và dòng bắt đầu `#` bị bỏ qua)

```
branches.txt   maChiNhanh;tenChiNhanh
documents.txt  loai;ma;tieu de;nam;tong so ban;...truong rieng
                 BOOK/REFERENCE: tac gia;nxb        TEXTBOOK: tac gia;nxb;ma hoc phan
                 MAGAZINE: so phat hanh;thang       THESIS: tac gia;nguoi huong dan
                 EBOOK;ma;tieu de;nam;tac gia;so nguoi doc dong thoi;so ngay doc   (khong co "tong so ban")
readers.txt    loai;ma the;ho ten;ngay het han;...  STUDENT: khoa | LECTURER: bo mon | GUEST: tien dat coc
inventory.txt  maChiNhanh;maTaiLieu;soBanKhaDung    (ghi cả dòng 0, xem mục 7)
loans.txt      maPhieu;maBanDoc;maTaiLieu;ngayMuon;hanTra;ngayTraHoac-;chiNhanhMuon;chiNhanhTra;expired(0|1)
               (cũng chấp nhận dạng 6 trường của đề, không có chi nhánh và expired)
```
Số bản còn trong kho **không** lưu thành trường riêng của tài liệu: khi nạp tính lại từ tồn kho các chi nhánh.
Phiếu lưu **hạn trả** thay vì tính lại từ ngày mượn (quy tắc thời hạn có thể đổi, phiếu cũ phải giữ nguyên).

## 6. Dữ liệu mẫu và dữ liệu hỏng

`data/` nạp sạch, không có dòng lỗi. Các tình huống để demo (ngày hiện hành 28/11/2026):

| Bạn đọc | Tình huống |
|---|---|
| SV003 | đang có phiếu quá hạn (P0021) → mượn bị từ chối |
| SV004 | thẻ hết hạn từ 15/11/2026 → mượn bị từ chối |
| KH003 | tiền đặt cọc 50.000 đ → mượn bị từ chối |
| SV002, GV002, KH001, SV004 | các phiếu quá hạn để thử chức năng 6 và trả muộn (phí theo ngày, miễn phạt, luỹ tiến) |
| GV003 / E001 | EBook đang đọc; SV003 / E002: phiếu EBook đã bị thu hồi |

`data_corrupt/` có 23 dòng lỗi: trùng mã (chi nhánh, tài liệu, bạn đọc, phiếu), thiếu/thừa trường, loại lạ, số sai định dạng,
số âm, ngày không hợp lệ (31/02/2026, 32/10/2026), EBook với số người đọc 0, phiếu trỏ tới mã không tồn tại, hạn trả
trước ngày mượn, ngày trả trước ngày mượn, số phiếu chưa trả vượt tổng số bản, và thiếu hẳn `inventory.txt`.
Mỗi dòng hỏng được báo ra `cerr` dạng `tên-file:số-dòng: lý do` rồi bỏ qua.

## 7. Kiểm thử

| Test | Kiểm tra |
|---|---|
| `test_document`, `test_reader`, `test_loan` | cây Document, cây Reader + chính sách phạt, Loan |
| `test_borrow_rules` | **cả 8 trường hợp từ chối mượn** (mục 2.3), biên ngày hết hạn và tiền cọc 100.000 đ, hạn trả theo hệ số, phí trễ cả 3 chính sách |
| `test_module5`, `test_data_load` | nghiệp vụ biến thể C/E; nạp dữ liệu mẫu |
| `test_report`, `test_menu` | thống kê (kịch bản tính tay) và Menu với đầu vào giả lập |
| `test_sample_data` | `data/` nạp sạch, đủ loại, bất biến `0 <= available <= totalCopies`, báo cáo khớp số tính tay, lưu rồi nạp lại |
| `test_corrupt_data` | từng dòng hỏng được báo đúng số dòng, không báo thừa/thiếu; thư mục không tồn tại; `inventory.txt` mâu thuẫn |

`make asan` chạy tất cả với `-fsanitize=address,undefined`; kết quả: `docs/kiem-tra-ro-ri.txt`.

## 8. Thay đổi so với bản M1–M5 ban đầu

Bản này đã gồm các sửa nhỏ sau (xem `docs/thay-doi-so-voi-ban-goc.patch`):

- `src/Factories.h` (mới, 1 dòng): `Library.cpp` và test include `"Factories.h"` nhưng file thật là `FactoryFunctions.h`.
- `Library::branches()`; `Document::author()` ảo (+ override ở `Book`, `Thesis`, `EBook`) để tìm theo tác giả không cần `dynamic_cast`.
- `Library::load`: tồn kho mâu thuẫn với tổng số bản trước đây làm chương trình **abort** (`std::invalid_argument` không bắt);
  nay báo `inventory.txt:0: ...` và tiếp tục, đúng yêu cầu "không bao giờ dừng đột ngột".
- `tests/optional/test_data_load.cpp`: số lượng theo bộ dữ liệu mẫu mới.

## 9. Hạn chế đã biết

- Từ chối mượn vì **thẻ hết hạn** và vì **khách đặt cọc thiếu** dùng chung một thông báo (`Library::borrow` gọi `canBorrow`).
  Hai trường hợp vẫn được kiểm thử riêng, nhưng thông báo chưa tách.
- Không ghi lịch sử chuyển bản giữa chi nhánh, nên không thống kê được số lượt chuyển.
- `finesByMonth` tính lại phí bằng chính sách hiện tại của bạn đọc (Loan không lưu số phí đã thu).
- `inventory.txt` phải ghi cả dòng 0: khi nạp, mỗi tài liệu vật lý được đặt tạm vào chi nhánh đầu tiên rồi `inventory.txt` ghi đè các dòng có mặt.

## 10. Phân công (điền tên thành viên)

| Module | Nội dung | Thành viên |
|---|---|---|
| M1 | Date, Loan | … |
| M2 | Cây Document, `parseDocument` | … |
| M3 | Cây Reader, FinePolicy, `parseReader` | … |
| M4 | Repository<T>, nạp/lưu, `parseLoan`, dữ liệu hỏng | … |
| M5 | Nghiệp vụ Library, biến thể C và E | … |
| M6 | Report, Menu, bộ dữ liệu mẫu và dữ liệu hỏng, test quy tắc mượn | … |
