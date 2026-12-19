# Thực nghiệm mở rộng QS1 (mục 2.9.5)

Chạy riêng QS1 gốc và QS1_SMALL_FIRST (đệ quy nhánh nhỏ, lặp nhánh lớn) trên cùng các file trong data_test, cùng máy và cùng GCC C++17 -O2. Không thay đổi QS1 trong bộ 8 thuật toán chính. Dùng run(SortFunction, ...) của common.h để đo theo hai lượt, kiểm tra với std::sort; đổi thứ tự hai phiên bản theo rep chẵn/lẻ để giảm sai lệch do thứ tự.

- n = 1000, 2000, 4000, 8000, 16000; random, sorted, reversed, dup; rep = 0..4.
- QS1 gốc bỏ qua sorted/reversed khi n > 4000 theo giới hạn phòng ngừa tràn stack của TV1. Đây không phải lỗi stack overflow đã quan sát được.
- Tổng 180 dòng hợp lệ: 80 QS1 gốc, 100 QS1_SMALL_FIRST; 80 cặp đầu vào đo cả hai; 20 đầu vào chỉ đo bản cải tiến. Tổng hợp 36 nhóm, mỗi nhóm 5 rep.
- Kiểm tra cmp và assign bằng nhau trong từng cặp (giữ nguyên phân hoạch Lomuto); ghi time_ms, cmp, assign, calls, max_depth, ok.
- Kết quả phải đo trên máy TV1, không dùng thời gian chạy thử môi trường khác. Không gộp CSV mở rộng vào raw_ALL.csv. Không ghi đè raw_TV1.csv/summary_TV1.csv.

## VS Code trên Windows

Mở thư mục gốc repo. Ctrl+Shift+P → Tasks: Run Task → TV1: Do QS1 cai tien (180 luot). Task tự biên dịch, chạy và tổng hợp. Giữ nguyên task mặc định Ctrl+Shift+B dành cho kiểm thử QS1/QS4/QS5.

## Chạy thủ công (PowerShell, tại thư mục gốc)

```powershell
New-Item -ItemType Directory -Path build -Force | Out-Null
g++ -O2 -std=c++17 -Wall -Wextra -Wpedantic src/qs1.cpp tools/run_qs1_extension.cpp -o build/run_qs1_extension.exe
.\build\run_qs1_extension.exe
g++ -O2 -std=c++17 tools/aggregate.cpp -o build/aggregate.exe
.\build\aggregate.exe results/summary_QS1_extension.csv results/raw_QS1_extension.csv
```

Chỉ chạy lệnh tiếp theo khi lệnh trước thành công. Chương trình chỉ chuyển file tạm thành CSV chính thức khi đủ 180 dòng; không ghi đè CSV đã hoàn tất. Nếu muốn đo lại, đổi tên hai file CSV mở rộng cũ trước. Đo thời gian không chứng minh cận thời gian tốt hơn: thuật toán vẫn có worst-case Θ(n²), cải tiến chủ yếu giới hạn độ sâu stack ở O(log n).
