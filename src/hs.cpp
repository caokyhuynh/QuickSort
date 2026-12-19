#include "common.h"

namespace {
// Heap chiếm các vị trí [0, size). Chỉ các nút trước size/2 mới có con.
void siftDown(std::vector<int>& a, std::size_t root, std::size_t size) {
    while (root < size / 2) {
        std::size_t child = 2 * root + 1;
        if (child + 1 < size && GT(a[child + 1], a[child])) {
            ++child;
        }
        if (GE(a[root], a[child])) break;
        SWAP(a[root], a[child]);
        root = child;
    }
}
}

void sort_HS(std::vector<int>& a, unsigned /*seed*/) {
    // Xây max-heap từ nút cha cuối cùng về gốc.
    for (std::size_t i = a.size() / 2; i > 0; --i) {
        siftDown(a, i - 1, a.size());
    }
    // Đưa phần tử lớn nhất ra cuối và thu nhỏ vùng heap.
    for (std::size_t size = a.size(); size > 1; --size) {
        SWAP(a[0], a[size - 1]);
        siftDown(a, 0, size - 1);
    }
}
