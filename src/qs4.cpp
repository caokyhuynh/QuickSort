#include "common.h"
#include <iostream>
#include <vector>
#include <algorithm>  // Sử dụng swap và kiểm thử bằng sort

using namespace std;

// Phân hoạch Lomuto với pivot là phần tử giữa
int partitionQS4(vector<int>& a, int left, int right) {

    // Bước 1: Tính chỉ số phần tử giữa
    int mid = left + (right - left) / 2;

    // Bước 2: Đưa phần tử giữa về cuối mảng
    SWAP(a[mid], a[right]);

    // Bước 3: Lấy giá trị pivot sau khi hoán đổi
    int pivot = a[right];

    // Bước 4: Thực hiện phân hoạch Lomuto
    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (LE(a[j], pivot)) {
            i++;
            SWAP(a[i], a[j]);
        }
    }

    // Bước 5: Đưa pivot về đúng vị trí
    SWAP(a[i + 1], a[right]);

    // Trả về chỉ số của pivot
    return i + 1;
}

void quickSortQS4(vector<int>& a, int left, int right) {
    Scope scope;

    // Bước 1: Điều kiện dừng
    if (left >= right) {
        return;
    }

    // Bước 2: Gọi partitionQS4()
    int pivotIndex = partitionQS4(a, left, right);

    // Bước 3: Đệ quy bên trái pivot
    quickSortQS4(a, left, pivotIndex - 1);

    // Bước 4: Đệ quy bên phải pivot
    quickSortQS4(a, pivotIndex + 1, right);

}

// Kiểm tra tính đúng đắn của QS4
bool testQS4(const vector<int>& data) {

    // Tạo hai bản sao dữ liệu
    vector<int> a = data;
    vector<int> b = data;

    // Sắp xếp bằng QS4
    quickSortQS4(a, 0, static_cast<int>(a.size()) - 1);

    // Sắp xếp bằng thuật toán thư viện để đối chứng
    sort(b.begin(), b.end());

    // So sánh hai kết quả
    return a == b;
}

void sort_QS4(vector<int>& a, unsigned /*seed*/) {
    quickSortQS4(a, 0, last_index(a));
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
        bool ok = testQS4(testCases[i]);

        // In kết quả kiểm thử
        cout << "Test " << i + 1 << ": "
             << (ok ? "PASS" : "FAIL") << endl;
    }

    // Kết thúc chương trình kiểm thử
    return 0;
}
#endif
