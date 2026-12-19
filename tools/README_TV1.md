# TV1 - Thuc nghiem QS1, QS4, QS5

Chuong trinh: `tools/run_tv1.cpp`. Phan nay chi chay 3 thuat toan TV1, khong thay the `run_all.cpp` cua TV3.

## Chay tren Windows PowerShell

Mo terminal trong repo (bat ky thu muc con nao), sau do:

```powershell
cd (git rev-parse --show-toplevel)
New-Item -ItemType Directory -Path build -Force | Out-Null
g++ -O2 -std=c++17 -Wall -Wextra -Wpedantic src/qs1.cpp src/qs4.cpp src/qs5.cpp tools/run_tv1.cpp -o build/run_tv1.exe
if ($LASTEXITCODE -eq 0) {
    .\build\run_tv1.exe 1000
}
```

Khi da kiem tra file CSV, tiep tuc:

```powershell
.\build\run_tv1.exe 4000
```

Data dau vao mac dinh la `data_test/` (da co 160 tep trong repo). Doi duong dan hoac gioi han:

```powershell
.\build\run_tv1.exe 4000 data_test results/raw_TV1.csv
```

CSV dau ra: `results/raw_TV1.csv`. Header dung chuan:
`algo,datatype,n,rep,time_ms,cmp,assign,calls,max_depth,ok`.

- `run()` cua `src/common.h` tu chay 2 luot, dem va do thoi gian rieng. Voi n <= 4000, luot do thoi gian duoc lap 20 lan.
- Moi cau hinh (algo, datatype, n) co 5 `rep` (0..4). Seed truyen la rep; QS1/QS4/QS5 khong su dung seed de chon chot.
- Mot dong chi duoc ghi khi `ok = 1`. Ghi va flush tung dong de giam mat so lieu khi ngat.
- Chay lai cung CSV se **bo qua cac dong da do**, khong nhan doi ban ghi. Nho chay cung mot may; neu doi cau hinh may, dung CSV moi.
- 1000: du kien 60 dong du lieu (+ 1 dong header). 4000: 180 dong du lieu (+ 1 dong header) neu chay day du.

## Bao ve ngan xep voi n lon

QS1 su dung Lomuto pivot cuoi va de quy hai nhanh, nen `sorted`/`reversed` co do sau O(n). QS1 va QS4 voi `dup` cung co the suy bien.

Chuong trinh **chu dong bo qua** mot so ca co nguy co tran stack:
- QS1: sorted/reversed khi n > 4000.
- QS1 va QS4: dup khi n > 16000.

Nhung ca bo qua **khong ghi vao CSV**, va **khong duoc goi la da bi stack overflow** (vi chua thu). Ham `run()` khong the bat crash stack overflow bang C++ exception. Neu can do tung ca nguy hiem, nhom phai thu tren moi truong co stack phu hop va ghi ro ket qua thuc te; khong duoc tu dien so lieu.

## Xem CSV va tong hop tham khao

```powershell
(Import-Csv results/raw_TV1.csv).Count
g++ -O2 -std=c++17 tools/aggregate.cpp -o build/aggregate.exe
if ($LASTEXITCODE -eq 0) {
    .\build\aggregate.exe results/summary_TV1.csv results/raw_TV1.csv
}
```

`aggregate.cpp` thuoc TV3; chi su dung, khong sua. Dung `results/summary_TV1.csv` de xem rieng. Bieu do thoi gian so sanh **ca 8 thuat toan** phai lay tu 1 lan chay chung tren 1 may theo STANDARDS.md.

Ghi cau hinh may TV1 vao `results/machine_TV1.txt` (CPU, RAM, Windows, GCC `g++ --version`) truoc khi ghi so lieu vao bao cao. Khong su dung so thoi gian do tren may khac de thay the.
