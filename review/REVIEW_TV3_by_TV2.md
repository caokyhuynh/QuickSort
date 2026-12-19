# Biên bản review code TV3 (người review: TV2)

Phạm vi: `src/ms.cpp`, `src/hs.cpp`, `tools/run_all.cpp`, `tools/aggregate.cpp`, `tools/frame.h`, `tools/viewer.cpp`.
Ngày review: 19/12/2026. Môi trường kiểm tra: g++ C++17 `-O2`, chạy trên `data_test/` của repo.
Mọi nhận xét dưới đây đã được kiểm chứng bằng cách biên dịch và chạy (cột "Bằng chứng").
Bản nháp được soạn với sự hỗ trợ của Claude (Anthropic); TV2 tự chạy lại các lệnh trước khi gửi TV3.

## A. Phần đã đúng (xác nhận)

| # | File | Nội dung kiểm | Kết quả |
|---|---|---|---|
| A1 | ms.cpp | Trộn ổn định: khi bằng nhau lấy phần tử bên trái (`LE(tmp[left], tmp[right])`) | Đúng |
| A2 | ms.cpp | Mảng phụ `tmp` cấp phát một lần trong `sort_MS`; đếm mọi lần ghi vào `tmp` và ghi trả về bằng `SET` | Đúng quy ước STANDARDS mục 4 |
| A3 | hs.cpp | Không đệ quy nên `calls = 0`, `max_depth = 0`; siftDown dùng 2 so sánh mỗi tầng (`GT` chọn con lớn, `GE` so với cha) | `test_hs`: PASS 1000 mảng + 8 ca biên |
| A4 | run_all.cpp | Ghi đủ 10 cột đúng schema `algo,datatype,n,rep,time_ms,cmp,assign,calls,max_depth,ok` | `run_all data_test out 1000` → 160 dòng, QS1 sorted n=1000 có cmp = 499500 = n(n−1)/2 |
| A5 | aggregate.cpp | Dùng Welford tính trung bình và độ lệch chuẩn mẫu (chia n−1); chặn trùng `rep` | Đúng |

## B. Nhận xét cần sửa

| # | Mức độ | File | Vấn đề | Bằng chứng | Đề xuất |
|---|---|---|---|---|---|
| B1 | **Cao** | run_all.cpp | Không chặn các ca đệ quy sâu. QS1 trên sorted/reversed có độ sâu = n; QS2, QS3 (Lomuto) trên `dup` n=128000 sâu ≈ 13 000. Trên Windows stack mặc định chỉ vài MB nên chương trình **crash (không phải exception)**, mất cả lần chạy 8 thuật toán. | QS1 `sorted_128000_0` với stack 2 MB: Segmentation fault. `run_tv2` (QS2/QS3/QS6) với stack 1 MB: crash ở QS2 dup 128000. | Thêm vào lệnh biên dịch (MinGW): `-Wl,--stack,268435456`. Hoặc bỏ qua có ghi chú các ca nguy hiểm như `skip_stack_risk` trong `run_tv1.cpp`. Ghi rõ trong STANDARDS mục 5. |
| B2 | Trung bình | run_all.cpp | Nếu chương trình bị dừng giữa chừng (crash, Ctrl+C), thư mục `<out>.partial` còn lại, lần chạy sau báo "Thu muc da ton tai" dù thư mục kết quả chưa có. Đồng thời không chạy tiếp được, phải đo lại từ đầu cả 8 thuật toán. | Tạo sẵn `/tmp/ra.partial` rồi chạy `run_all data_test /tmp/ra 1000` → exit 1, thông báo trên. | Khi khởi động: nếu `.partial` tồn tại thì báo rõ "lần trước bị dừng, xóa `<out>.partial` rồi chạy lại", hoặc cho phép chạy tiếp như `run_tv1`/`run_tv2`. |
| B3 | Trung bình | viewer.cpp | Viewer chưa dùng các hàm `frames_*` khai báo trong `frame.h`: dữ liệu là mảng cố định `{4,1,6,2,5,3}`, hàm `record()` riêng chỉ có Lomuto, tiêu đề cố định "QUICKSORT / Lomuto", chưa có phím chọn thuật toán (STANDARDS mục 8, sheet TV3 ngày 02/12). Đây là phần được chấm trong rubric. | Đọc mã: `main()` gọi `record(a, ...)`; `grep frames_` không có lời gọi nào. | Cho `main()` nhận thuật toán (phím 1–8 hoặc tham số dòng lệnh), gọi `frames_qsX(a)` tương ứng, hiển thị tên thuật toán ở tiêu đề. TV2 đã có `tools/frames_tv2.cpp` (frames_qs2/3/6) để nối vào. |
| B4 | Thấp | viewer.cpp | Lệnh biên dịch ở dòng 1 (`g++ ... tools/viewer.cpp -o viewer.exe`) sẽ thiếu các file định nghĩa frames khi B3 được sửa. | Đọc mã. | Đổi thành `g++ -std=c++17 -O2 tools/viewer.cpp tools/frames_tv1.cpp tools/frames_tv2.cpp tools/frames_tv3.cpp -o viewer.exe` (tên file theo thỏa thuận nhóm). |
| B5 | Thấp | run_all.cpp | Cột `ok` ghi `true`, trong khi `run_tv1.cpp` (và `run_tv2.cpp`) ghi `1`. `aggregate` chấp nhận cả hai nhưng schema không thống nhất. | Dòng 2 của `raw_ALL.csv`: `...,21,true`; `raw_TV1.csv` dùng `1`. | Thống nhất một giá trị và ghi vào STANDARDS mục 6. |
| B6 | Thấp | run_all.cpp | Lệnh biên dịch trong comment không có `src/common.cpp`. Hiện vẫn liên kết được vì `run_all` gọi `run(SortFunction, ...)`, nhưng sẽ lỗi liên kết nếu sau này gọi `run("QS1", ...)` theo tên. | Biên dịch đúng lệnh trong comment: thành công. | Thêm `src/common.cpp` vào lệnh, hoặc ghi chú vì sao không cần. |
| B7 | Thấp | aggregate.cpp | Comment đầu file nhắc `README.txt` nhưng repo không có file này. Khi một nhóm chỉ có 1 lần đo, cột `_std` để trống mà không cảnh báo; chương trình cũng không báo khi thiếu `rep` (ít hơn 5). | Đọc mã; `ls` repo không có README.txt. | Sửa comment trỏ tới `README.md`; in cảnh báo ra màn hình khi `reps < 5`. |

## C. Câu hỏi cho TV3 (để chuẩn bị vấn đáp)

1. Vì sao HeapSort thường chậm hơn QuickSort trên dữ liệu random dù cùng Θ(n log n)? (Gợi ý: truy cập bộ nhớ nhảy cóc 2i+1, cmp gần gấp đôi: n=1000 HS cmp = 16 870, MS = 8 714.)
2. MergeSort có `max_depth` = ⌈log2 n⌉ + 1; vì sao `calls` = 2n − 1?
3. `run_all` lặp thuật toán ở vòng ngoài cùng; thứ tự này có làm thời gian các thuật toán chạy sau bị ảnh hưởng bởi nhiệt độ máy hoặc cache không?
