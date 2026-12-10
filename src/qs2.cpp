#include "common.h"
#include <random>

namespace {
int partition_random(std::vector<int>& a, int lo, int hi, std::mt19937& rng) {
    const int chosen = lo + static_cast<int>(rng() % (hi - lo + 1));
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

void quicksort_random(std::vector<int>& a, int lo, int hi, std::mt19937& rng) {
    Scope scope; // Đếm cả lời gọi vào đoạn rỗng hoặc một phần tử.
    if (lo >= hi) return;
    const int pivot_index = partition_random(a, lo, hi, rng);
    quicksort_random(a, lo, pivot_index - 1, rng);
    quicksort_random(a, pivot_index + 1, hi, rng);
}
}

void sort_QS2(std::vector<int>& a, unsigned seed) {
    std::mt19937 rng(seed);
    quicksort_random(a, 0, last_index(a), rng);
}
