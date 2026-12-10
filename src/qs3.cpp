#include "common.h"

namespace {
int median_index(const std::vector<int>& a, int lo, int mid, int hi) {
    // Mỗi đường đi dùng 2 hoặc 3 so sánh, kể cả khi các giá trị trùng nhau.
    if (LT(a[lo], a[mid])) {
        if (LT(a[mid], a[hi])) return mid;
        if (LT(a[lo], a[hi])) return hi;
        return lo;
    }
    if (LT(a[lo], a[hi])) return lo;
    if (LT(a[mid], a[hi])) return hi;
    return mid;
}

int partition_median(std::vector<int>& a, int lo, int hi) {
    const int mid = lo + (hi - lo) / 2;
    const int chosen = median_index(a, lo, mid, hi);
    SWAP(a[chosen], a[hi]);
    const int pivot = a[hi];
    int boundary = lo - 1;
    for (int current = lo; current < hi; ++current) {
        if (LE(a[current], pivot)) {
            ++boundary;
            SWAP(a[boundary], a[current]);
        }
    }
    SWAP(a[boundary + 1], a[hi]);
    return boundary + 1;
}

void quicksort_median(std::vector<int>& a, int lo, int hi) {
    Scope scope;
    if (lo >= hi) return;
    const int pivot_index = partition_median(a, lo, hi);
    quicksort_median(a, lo, pivot_index - 1);
    quicksort_median(a, pivot_index + 1, hi);
}
}

void sort_QS3(std::vector<int>& a, unsigned /*seed*/) {
    quicksort_median(a, 0, last_index(a));
}
