#include "common.h"

namespace {
void quicksort_three_way(std::vector<int>& a, int lo, int hi) {
    Scope scope;
    if (lo >= hi) return;
    const int pivot = a[lo + (hi - lo) / 2];
    int less = lo;
    int current = lo;
    int greater = hi;
    // [lo, less) < pivot, [less, current) == pivot, (greater, hi] > pivot.
    while (current <= greater) {
        if (LT(a[current], pivot)) {
            SWAP(a[less], a[current]);
            ++less;
            ++current;
        } else if (GT(a[current], pivot)) {
            SWAP(a[current], a[greater]);
            --greater; // Giá trị vừa chuyển đến current vẫn cần được xét.
        } else {
            ++current;
        }
    }
    quicksort_three_way(a, lo, less - 1);
    quicksort_three_way(a, greater + 1, hi);
}
}

void sort_QS6(std::vector<int>& a, unsigned /*seed*/) {
    quicksort_three_way(a, 0, last_index(a));
}
