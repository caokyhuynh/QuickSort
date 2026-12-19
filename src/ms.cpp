#include <cstddef>
#include <vector>

#ifdef MS_SELF_TEST
#include "../tests/ms_test_counters.h"
#else
#include "common.h"  // Giao diện LE, SET, Scope do TV2 cung cấp.
#endif

namespace {
// Sắp xếp đoạn [lo, hi). Hai nửa đã được sắp trước khi trộn.
void mergeSort(std::vector<int>& a, std::vector<int>& tmp,
               std::size_t lo, std::size_t hi) {
    Scope scope;
    if (hi - lo <= 1) return;

    const std::size_t mid = lo + (hi - lo) / 2;
    mergeSort(a, tmp, lo, mid);
    mergeSort(a, tmp, mid, hi);

    for (std::size_t k = lo; k < hi; ++k) {
        SET(tmp[k], a[k]);
    }

    std::size_t left = lo;
    std::size_t right = mid;
    for (std::size_t k = lo; k < hi; ++k) {
        // Khi hai giá trị bằng nhau, lấy phần tử bên trái trước.
        if (right == hi || (left < mid && LE(tmp[left], tmp[right]))) {
            SET(a[k], tmp[left]);
            ++left;
        } else {
            SET(a[k], tmp[right]);
            ++right;
        }
    }
}
}

void sort_MS(std::vector<int>& a, unsigned /*seed*/) {
    std::vector<int> tmp(a.size());
    mergeSort(a, tmp, 0, a.size());
}
