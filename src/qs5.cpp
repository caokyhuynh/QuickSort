#include "common.h"
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Phân hoạch Hoare với pivot là phần tử giữa
int partitionQS5(vector<int>& a, int left, int right) {

    // Bước 1: Chọn pivot giữa
   // Chọn phần tử giữa làm pivot, tránh tràn số nguyên
    int pivot = a[left + (right - left) / 2];;
    // Bước 2: Khởi tạo hai con trỏ i và j
    int i = left - 1;
    int j = right + 1;

    while (true) {

        // Bước 3: Dùng do...while để di chuyển i
        do {
            i++;
        } while (LT(a[i], pivot));
        // Bước 4: Dùng do...while để di chuyển j
        do {
            j--;
        } while (GT(a[j], pivot));
        // Bước 5: Kiểm tra điều kiện kết thúc
        if (i >= j) {
            return j;
        }
        // Bước 6: Hoán đổi hai phần tử
        SWAP(a[i], a[j]);
    }
}
// Sắp xếp QuickSort bằng phân hoạch Hoare
void quickSortQS5(vector<int>& a, int left, int right) {
    Scope scope;

    // Bước 1: Kiểm tra điều kiện dừng
    if (left >= right) {
        return;
    }

    // Bước 2: Xác định ranh giới phân hoạch
    int splitIndex = partitionQS5(a, left, right);

    // Bước 3: Đệ quy sắp xếp mảng con trái
    quickSortQS5(a, left, splitIndex);

    // Bước 4: Đệ quy sắp xếp mảng con phải
    quickSortQS5(a, splitIndex + 1, right);
}

// Kiểm tra tính đúng đắn của QS5
bool testQS5(const vector<int>& data) {

    // Tạo hai bản sao dữ liệu
    vector<int> a = data;
    vector<int> b = data;

    // Sắp xếp bằng QS5
    quickSortQS5(a, 0, static_cast<int>(a.size()) - 1);

    // Sắp xếp bằng thuật toán thư viện
    sort(b.begin(), b.end());

    // So sánh kết quả
    return a == b;
}

void sort_QS5(vector<int>& a, unsigned /*seed*/) {
    quickSortQS5(a, 0, last_index(a));
}

#ifdef QUICKSORT_STANDALONE_TEST
int main() {

    // Danh sách các mảng cần kiểm thử
    vector<vector<int>> testCases = {
        {7, 2, 9, 1, 6, 3, 5}, // Ngẫu nhiên
        {1, 2, 3, 4, 5},       // Tăng dần
        {5, 4, 3, 2, 1},       // Giảm dần
        {3, 1, 3, 2, 1},       // Nhiều phần tử trùng lặp
        {5, 5, 5, 5},          // Tất cả giống nhau
        {2, 1},                // Hai phần tử
        {9},                   // Một phần tử
        {}                     // Mảng rỗng
    };

    // Duyệt qua từng trường hợp kiểm thử
    for (int i = 0; i < static_cast<int>(testCases.size()); i++) {

        // Kiểm tra thuật toán trên mảng thứ i
        bool ok = testQS5(testCases[i]);

        // In kết quả kiểm thử
        cout << "Test " << i + 1 << ": "
             << (ok ? "PASS" : "FAIL") << endl;
    }

    // Kết thúc chương trình kiểm thử
    return 0;
}
#endif
