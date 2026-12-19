# TV2 - Cụm 2 (QS2, QS3, QS6): chạy thực nghiệm, minh họa, LeetCode

Hướng dẫn chung của cả dự án nằm ở `README.md` ở thư mục gốc. File này ghi chi tiết phần TV2:

| File | Việc trong sheet TV2 |
|---|---|
| `tools/run_tv2.cpp` | Ngày 7 (29/11), Giai đoạn 3: `results/raw_QS2.csv`, `raw_QS3.csv`, `raw_QS6.csv` |
| `results/machine_TV2.txt` | Ngày 7: cấu hình máy TV2 (**TV2 tự điền**) |
| `tools/frames_tv2.cpp`, `tools/check_frames_tv2.cpp` | Ngày 10 (02/12), Giai đoạn 4: `frames_qs2/3/6` |
| `leetcode/lc75_sort_colors.cpp`, `leetcode/lc215_kth_largest.cpp` | Ngày 6 (28/11), Giai đoạn 3: LeetCode 75 và 215 |
| `review/REVIEW_TV3_by_TV2.md` | T1 (13/12), Giai đoạn đệm: review code TV3 |

Mã được soạn với sự hỗ trợ của Claude (Anthropic). Theo quy định liêm chính của đề, TV2 phải đọc hiểu
từng dòng, tự chạy lại trên máy mình và ghi công cụ AI vào Tài liệu tham khảo.

## 1. Chạy cụm 2 trên máy TV2 (Windows PowerShell, tại thư mục gốc repo)

```powershell
New-Item -ItemType Directory -Path build -Force | Out-Null
g++ -O2 -std=c++17 -Wall -Wextra -Wpedantic "-Wl,--stack,268435456" src/qs2.cpp src/qs3.cpp src/qs6.cpp tools/run_tv2.cpp -o build/run_tv2.exe
.\build\run_tv2.exe 1000      # chạy thử: 60 dòng, mở CSV kiểm tra
.\build\run_tv2.exe 128000    # chạy đủ: 480 dòng (3 thuật toán × 4 loại × 8 cỡ × 5 lần)
```

**Bắt buộc có cờ `-Wl,--stack,268435456`** (stack 256 MB). QS2 và QS3 dùng Lomuto nên trên `dup`
mọi phần tử bằng chốt dồn về một phía: độ sâu đệ quy ở n = 128000 khoảng 13 000. Khi thử với stack 1 MB,
chương trình bị crash ở QS2 dup n = 128000. Trên Linux/WSL dùng `ulimit -s unlimited` thay cho cờ này.

- Mặc định đọc `data_test/`, ghi vào `results/`. Đổi được: `run_tv2.exe 128000 data_test results`.
- Mỗi dòng chỉ được ghi khi `ok = 1` và được ghi ngay. Nếu bị ngắt, chạy lại đúng lệnh cũ: chương trình bỏ qua dòng đã đo và đo tiếp.
- Nếu đổi máy hoặc đổi trình biên dịch thì xóa 3 file CSV cũ rồi đo lại (không trộn số liệu hai máy).
- Thời gian tham khảo: khoảng 30 giây trên một máy chủ Linux; phần lâu nhất là QS2/QS3 trên dup cỡ lớn (gần 1 giây mỗi lượt).
- Đóng ứng dụng nặng, cắm sạc trước khi đo thời gian.

Sau khi chạy, điền `results/machine_TV2.txt`. Lấy thông tin bằng:

```powershell
Get-CimInstance Win32_Processor | Select-Object -ExpandProperty Name
[math]::Round((Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory / 1GB, 2)
(Get-CimInstance Win32_OperatingSystem).Caption
g++ --version
```

Kiểm tra số dòng rồi đẩy lên repo:

```powershell
(Import-Csv results/raw_QS2.csv).Count   # 160
(Import-Csv results/raw_QS3.csv).Count   # 160
(Import-Csv results/raw_QS6.csv).Count   # 160
git add tools/run_tv2.cpp tools/README_TV2.md results/raw_QS2.csv results/raw_QS3.csv results/raw_QS6.csv results/machine_TV2.txt
git commit -m "TV2: so lieu cum 2 (QS2, QS3, QS6) va machine_TV2"
git push
```

## 2. Tổng hợp riêng cụm 2 để vẽ biểu đồ (không cần đợi summary chung)

```powershell
g++ -O2 -std=c++17 tools/aggregate.cpp -o build/aggregate.exe
.\build\aggregate.exe results/summary_TV2.csv results/raw_QS2.csv results/raw_QS3.csv results/raw_QS6.csv
```

`summary_TV2.csv` có 96 dòng (3 × 4 × 8). Nhập vào Google Sheets, sheet riêng "Cụm 2", vẽ theo sheet "Mẫu biểu đồ".

Lưu ý khi chọn đường lý thuyết (sheet TV2 ghi "n log2 n cho mọi trường hợp", nhưng có một ngoại lệ):
- QS2, QS3 trên random/sorted/reversed và QS6 mọi loại: dùng c·n·log2(n).
- **QS2, QS3 trên dup: dùng c·n²**. Với 10 giá trị phân biệt, Lomuto suy biến, tỉ số cmp(2n)/cmp(n) xấp xỉ 4.
- Kiểm nhanh bằng tỉ số T(2n)/T(n): khoảng 2 là n log n, khoảng 4 là n².
- Số so sánh của QS2 phụ thuộc cách thư viện chuẩn cài `uniform_int_distribution` (STANDARDS mục 5), nên ghi rõ máy và trình biên dịch.

Thời gian trong biểu đồ chéo 8 thuật toán vẫn phải lấy từ lần chạy chung trên máy TV3 (STANDARDS mục 6).

## 3. Kiểm tra và in thử frames (chưa cần viewer)

```powershell
g++ -O2 -std=c++17 -Wall -Wextra tools/frames_tv2.cpp tools/check_frames_tv2.cpp -o build/check_frames_tv2.exe
.\build\check_frames_tv2.exe                       # kiểm tra 3000 mảng, mong đợi "PASS tat ca"
.\build\check_frames_tv2.exe QS6 4 1 6 2 5 3 5 1   # in từng bước một mảng
.\build\check_frames_tv2.exe QS2 7 3 9 1 5
.\build\check_frames_tv2.exe QS3 1 2 3 4 5 6 7 8   # thấy median-of-three cứu mảng đã sắp xếp
```

Quy ước trường `Frame` (đã ghi trong đầu file `frames_tv2.cpp`):
- QS2, QS3: `pivot` = vị trí chốt, `i` = ranh giới vùng ≤ chốt, `j` = phần tử đang xét.
- QS6: `i` = lt, `j` = gt (theo sheet TV2), `pivot` = vị trí `cur` đang xét; giá trị chốt ghi trong `note`.
  Báo TV3 để viewer tô ba vùng: [lo, i) nhỏ hơn, [i, pivot) bằng, (j, hi] lớn hơn chốt.
- QS2 dùng seed 0 (giống rep 0) nên lần chạy minh họa luôn ra cùng một chuỗi bước.
- Mảng tối đa 30 phần tử; ghi chú tiếng Việt UTF-8 giống viewer.

Gửi TV3: để viewer chọn được QS2/QS3/QS6, `main()` của viewer gọi `frames_qs2(a)` (…) thay cho `record()`,
và biên dịch kèm `tools/frames_tv2.cpp` (xem nhận xét B3, B4 trong `review/REVIEW_TV3_by_TV2.md`).

## 4. LeetCode 75 và 215

```powershell
g++ -O2 -std=c++17 -DLOCAL_TEST leetcode/lc75_sort_colors.cpp -o build/lc75.exe;   .\build\lc75.exe
g++ -O2 -std=c++17 -DLOCAL_TEST leetcode/lc215_kth_largest.cpp -o build/lc215.exe; .\build\lc215.exe
```

Nộp: mở trang bài, chọn C++, **chỉ dán phần `class Solution`** (từ dòng `class Solution {` đến `};`), bấm Submit,
chụp màn hình trạng thái Accepted kèm Runtime/Memory, lưu ảnh vào Drive (ví dụ `lc75_accepted_TV2.png`, `lc215_accepted_TV2.png`).

- 75 Sort Colors: một lần phân hoạch 3 nhánh quanh chốt 1, O(n) thời gian, O(1) bộ nhớ.
- 215 Kth Largest: QuickSelect chốt ngẫu nhiên + phân hoạch 3 nhánh, viết bằng vòng lặp. Trung bình O(n), xấu nhất O(n²).
  Dùng 3 nhánh vì LeetCode có test gần 10^5 số bằng nhau; Lomuto thuần sẽ suy biến O(n²) (cùng hiện tượng QS2/QS3 trên dup).

## 5. Sau khi xong, cập nhật sheet TV2

Đổi cột Trạng thái thành "Đã xong" cho: Ngày 6 (phần code và ảnh LeetCode), Ngày 7, Ngày 10 (frames), T1 (review code TV3).
Ngày 8 và Ngày 9 (biểu đồ, biện luận 2.9.2, mục 2.7.2) và các mục báo cáo, slide vẫn do TV2 làm.
