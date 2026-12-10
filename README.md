# QuickSort_Project
Phân tích và thiết kế giải thuật sắp xếp QuickSort bằng C++17.

## Phần TV2 và tích hợp sáu thuật toán

`src/common.h` cung cấp `Result`, bộ đếm, các hàm `LT`, `LE`, `GT`, `GE`,
`SWAP`, `SET`, `Scope` và hàm đo hai lượt. `src/common.cpp` chọn thuật toán
theo ID từ `QS1` đến `QS6`.

TV2 có ba file `qs2.cpp`, `qs3.cpp`, `qs6.cpp`. Các file `qs1.cpp`, `qs4.cpp`,
`qs5.cpp` của TV1 đã được nối vào cùng bộ đếm và bổ sung hàm `sort_QSx`.
Bản QS1 đệ quy nhánh nhỏ trước vẫn có trong `qs1.cpp` để dùng cho nghiên cứu
mở rộng. ID `QS1` chạy bản gốc đệ quy cả hai nhánh.

## Biên dịch và kiểm thử

Mở terminal tại thư mục chứa README, chạy các lệnh sau với GCC hỗ trợ C++17.
Trên Windows có thể thêm đuôi `.exe` cho tên chương trình.

```sh
g++ -O2 -std=c++17 -Wall -Wextra -Wpedantic src/common.cpp src/qs1.cpp src/qs2.cpp src/qs3.cpp src/qs4.cpp src/qs5.cpp src/qs6.cpp tests/test_sorts.cpp -o test_sorts
./test_sorts
```

Mỗi thuật toán được kiểm tra trên 1.000 mảng ngẫu nhiên có từ 0 đến 50 phần tử,
9 trường hợp biên và 4 file dữ liệu thật cỡ 1.000 trong `data_test/`.
Bộ test còn kiểm tra bộ đếm bằng kết quả tính tay, khả năng tái lập seed,
ngưỡng lặp 4.000 phần tử, bảo toàn đầu vào và phát hiện kết quả sắp xếp sai.

Có thể chạy lại chương trình test ban đầu của từng file TV1 bằng macro
`QUICKSORT_STANDALONE_TEST`. Ví dụ với QS1 như sau.

```sh
g++ -O2 -std=c++17 -DQUICKSORT_STANDALONE_TEST src/qs1.cpp -o test_qs1
./test_qs1
```

## Cách TV3 gọi từ chương trình chạy chung

Include `../src/common.h` nếu chương trình nằm trong `tools/`. Ví dụ sử dụng
trong hàm `main` như sau.

```cpp
std::vector<int> data = {7, 2, 9, 1, 6, 3, 5};
unsigned rep = 0;
Result result = run("QS2", data, rep);
// result.time_ms, result.cmp, result.assign, result.calls,
// result.max_depth, result.ok
```

Khi biên dịch chương trình đó, liên kết `src/common.cpp` và đủ sáu file
`src/qs1.cpp` đến `src/qs6.cpp`. Mỗi thuật toán có giao diện
`void sort_QSx(std::vector<int>& a, unsigned seed)`.
Các hàm `sort_QSx` sắp xếp tại chỗ. Hàm `run` giữ dữ liệu đầu vào của người gọi.
ID không hợp lệ làm `run` ném `std::invalid_argument`.

TV3 có thể gọi `run(sort_MS, data, rep)` hoặc `run(sort_HS, data, rep)` sau khi
viết các hàm tương ứng theo cùng chữ ký. Để gọi bằng chuỗi `"MS"` hoặc `"HS"`,
bổ sung khai báo và mục tương ứng trong bảng thuật toán của `common.cpp`.

## Quy ước đo

- Lượt đầu bật bộ đếm và lưu `cmp`, `assign`, `calls`, `max_depth`.
- Lượt sau tắt tăng bộ đếm và dùng `steady_clock`. Với n không quá 4.000,
  chạy 20 lần độc lập rồi lấy trung bình thời gian. Với n lớn hơn, chạy một lần.
- Mỗi lượt dùng bản sao mới và cùng seed. Sao chép mảng, tạo kết quả chuẩn
  bằng `std::sort` và đối chiếu kết quả đều nằm ngoài khoảng đo thời gian.
- `ok` chỉ đúng khi lượt đếm và tất cả lượt đo thời gian đều cho kết quả chuẩn.
- Bộ đếm dùng cờ bật/tắt lúc chạy. Lượt đo thời gian vẫn có chi phí kiểm tra cờ
  trong các hàm bọc. Cả sáu thuật toán sử dụng cùng cách đo này.
- `Scope` đặt trước điều kiện dừng, đếm cả đoạn rỗng và một phần tử. Độ sâu
  lời gọi gốc bằng 1. So sánh chỉ số và gán biến điều khiển không được đếm.
- `SWAP` tính 3 phép gán, kể cả đổi một ô với chính nó. `SET` tính 1 phép gán.
  QS3 tính cả so sánh chọn trung vị. QS6 tính cả hai so sánh khi thực hiện.
- QS2 tạo lại `mt19937` theo seed = rep mỗi lần gọi, chọn chốt bằng
  `std::uniform_int_distribution<int>(lo, hi)` theo yêu cầu TV2 đã xác nhận.
  Mỗi thread có bộ đếm riêng, mỗi lần `run` tự khôi phục
  trạng thái trước đó, kể cả khi thuật toán ném ngoại lệ.

Ba phần TV2 được triển khai trong `common.h` (bộ đo), `qs2.cpp` và `qs3.cpp`
(chốt ngẫu nhiên và trung vị ba phần tử), `qs6.cpp` (phân hoạch ba nhánh).
Bộ đếm sử dụng biến toàn cục `measurement::counters` với lưu trữ riêng theo
thread. Phiên bản này dùng cờ bật/tắt lúc chạy. `template<bool COUNT>` là
phương án tối ưu bổ sung được nêu trong yêu cầu.

Các thuật toán chính giữ đệ quy cả hai nhánh theo quy chuẩn. Dữ liệu lớn gây
phân hoạch lệch, đặc biệt QS1 trên sorted/reversed và Lomuto trên các giá trị
trùng nhau, có thể làm tràn ngăn xếp. Phạm vi kiểm thử ở đây gồm các ca nêu trên.

## Bàn giao

TV1 và TV3 dùng cùng `common.h`. Mỗi phép so sánh giá trị dùng hàm bọc tương
ứng, hoán đổi dùng `SWAP`, ghi phần tử dùng `SET`, hàm đệ quy đặt `Scope` ở đầu.
TV3 tiếp tục ghép `run_all.cpp` và xuất CSV theo schema trong `STANDARDS.md`.
Dữ liệu có sẵn trong ZIP nằm ở `data_test/`. Công cụ sinh dữ liệu cho phép
chọn thư mục đầu ra khi cần tái tạo.

Mã cập nhật được hỗ trợ bằng ChatGPT/Codex. Nhóm nên đọc, chạy thử, giải thích
được các hàm và ghi nhận việc dùng công cụ theo quy định đã ghi trong kế hoạch.
