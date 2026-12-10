#include "common.h"
#include <iostream>   
#include <vector>     
#include <algorithm>  // Sử dụng swap và kiểm thử bằng sort

using namespace std;  

// Phân hoạch Lomuto với pivot là phần tử cuối
int partition(vector<int>& a, int left, int right) {

    int pivot = a[right];  // Chọn phần tử cuối làm pivot
    int i = left - 1;  // Ranh giới cuối vùng chứa các phần tử <= pivot; ban đầu vùng này rỗng.

    for (int j = left; j < right; j++) {
        if (LE(a[j], pivot)) { // Đưa các phần tử nhỏ hơn hoặc bằng pivot vào vùng bên trái.
            i++;
            SWAP(a[i], a[j]);  // Đưa phần tử <= pivot vào vùng bên trái.
        }
    }

    SWAP(a[i + 1], a[right]);  // Đặt pivot vào vị trí đúng
    return i + 1;  // Trả về chỉ số của pivot
}

// Sắp xếp đoạn mảng từ left đến right bằng QuickSort
// QS1 gốc: đệ quy cả hai nhánh, có theo dõi độ sâu.
void quickSort(vector<int>& a, int left, int right,
               int depth, int& maxDepth) {
    Scope scope;

    // Ghi nhận cả những lời gọi vào đoạn rỗng hoặc một phần tử.
    maxDepth = max(maxDepth, depth);

    // Dừng khi đoạn đang xét có không quá một phần tử.
    if (left >= right) {
        return;
    }

    // Phân hoạch Lomuto, chọn pivot ở cuối.
    int pivotIndex = partition(a, left, right);

    // Gọi đệ quy nhánh trái ở tầng sâu hơn một đơn vị.
    quickSort(a, left, pivotIndex - 1, depth + 1, maxDepth);

    // Gọi đệ quy nhánh phải ở tầng sâu hơn một đơn vị.
    quickSort(a, pivotIndex + 1, right, depth + 1, maxDepth);
}

// depth là tầng hiện tại; maxDepth lưu tầng lớn nhất của lượt sắp xếp.
void quickSortSmallFirst(vector<int>& a, int left, int right,int depth, int& maxDepth) {
    Scope scope;
// Ghi nhận độ sâu ngay khi hàm được gọi, kể cả đoạn rỗng hoặc một phần tử.
    maxDepth = max(maxDepth, depth);
    // Chỉ phân hoạch khi đoạn đang xét có ít nhất 2 phần tử.
    while (left < right) {

        // Dùng phân hoạch Lomuto của QS1 để đặt pivot đúng vị trí.
        int pivotIndex = partition(a, left, right);

        // Tính số phần tử của hai nhánh, không tính pivot.
        int leftSize = pivotIndex - left;
        int rightSize = right - pivotIndex;

        // Trường hợp nhánh trái có ít phần tử hơn.
        if (leftSize < rightSize) {

            // Gọi đệ quy để sắp xếp nhánh nhỏ bên trái.
            quickSortSmallFirst(a, left, pivotIndex - 1, depth + 1, maxDepth);

            // Vòng lặp tiếp theo sẽ xử lý nhánh lớn bên phải.
            left = pivotIndex + 1;
        }
        // Trường hợp nhánh phải nhỏ hơn hoặc bằng nhánh trái.
        else {

            // Gọi đệ quy để sắp xếp nhánh nhỏ bên phải.
            quickSortSmallFirst(a, pivotIndex + 1, right, depth + 1, maxDepth);

            // Vòng lặp tiếp theo sẽ xử lý nhánh lớn bên trái.
            right = pivotIndex - 1;
        }
    }
}

// Hàm kiểm tra tính đúng đắn của QS1
bool testQuickSortSmallFirst(const vector<int>& data) {

       // Tạo ba bản sao độc lập từ cùng một đầu vào.
    vector<int> a = data;        // Dành cho QS1 gốc.
    vector<int> b = data;        // Dành cho bản mở rộng.
    vector<int> expected = data; // Dành cho kết quả đối chiếu.

    // Mỗi thuật toán có biến lưu độ sâu lớn nhất riêng.
    int maxDepthQS1 = 0;
    int maxDepthSmallFirst = 0;

    // Chạy QS1 gốc, bắt đầu tại tầng 1.
    quickSort(a, 0, static_cast<int>(a.size()) - 1, 1, maxDepthQS1);

    // Chạy bản mở rộng trên bản sao đầu vào ban đầu, cũng từ tầng 1.
    quickSortSmallFirst(b, 0, static_cast<int>(b.size()) - 1,
                       1, maxDepthSmallFirst);

    // Tạo kết quả chuẩn để kiểm tra cả hai thuật toán.
    sort(expected.begin(), expected.end());

    // In độ sâu của hai phiên bản trên cùng một dòng.
    // main sẽ in tiếp số thứ tự test và trạng thái PASS/FAIL.
    cout << "QS1_depth = " << maxDepthQS1
         << " | SmallFirst_depth = " << maxDepthSmallFirst
         << " | ";

    // Test chỉ PASS khi cả hai phiên bản đều sắp xếp đúng.
    return a == expected && b == expected;
}

void sort_QS1(vector<int>& a, unsigned /*seed*/) {
    int maxDepth = 0;
    quickSort(a, 0, last_index(a), 1, maxDepth);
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
    // Tạo thêm một mảng tăng dần gồm 1.000 phần tử.
    vector<int> sorted1000(1000);

    // Điền lần lượt các giá trị từ 0 đến 999.
    for (int i = 0; i < 1000; i++) {
        sorted1000[i] = i;
    }

    // Thêm vào cuối danh sách; mảng này sẽ trở thành Test 9.
    testCases.push_back(sorted1000);

    // Duyệt qua từng trường hợp kiểm thử
    for (int i = 0; i < static_cast<int>(testCases.size()); i++) {

        // Kiểm tra thuật toán trên mảng thứ i
        bool ok = testQuickSortSmallFirst(testCases[i]);

        // In kết quả kiểm thử
        cout << "Test " << i + 1 << ": "
             << (ok ? "PASS" : "FAIL") << endl;
    }

    // Kết thúc chương trình kiểm thử
    return 0;
}
#endif
