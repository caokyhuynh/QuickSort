#include "ms_test_counters.h"
#include <climits>
#include <iostream>
#include <random>
#include <vector>

void sort_MS(std::vector<int>& a, unsigned seed);

bool check(std::vector<int> a) {
    auto expected = a;
    std::sort(expected.begin(), expected.end());
    counts = {};
    sort_MS(a, 0);
    if (a == expected && counts.depth == 0) return true;
    std::cerr << "FAIL: n=" << a.size() << '\n';
    return false;
}

int main() {
    const std::vector<std::vector<int>> edgeCases = {
        {}, {7}, {2,1}, {1,2,3,4}, {5,4,3,2,1},
        {3,3,3,3}, {-4,0,-4,2,1}, {INT_MAX,INT_MIN,0}
    };
    for (const auto& a : edgeCases)
        if (!check(a)) return 1;

    std::mt19937 rng(24);
    for (int i = 0; i < 1000; ++i) {
        std::vector<int> a(rng() % 51);
        for (int& value : a) value = static_cast<int>(rng() % 101) - 50;
        if (!check(a)) {
            std::cerr << "seed=24, test=" << i << '\n';
            return 1;
        }
    }
    if (!check({2,1}) || counts.cmp != 1 || counts.assign != 4 ||
        counts.calls != 3 || counts.max_depth != 2) {
        std::cerr << "FAIL: counters\n";
        return 1;
    }
    std::cout << "PASS: 1000 random arrays + 8 edge cases\n"
              << "[2,1]: cmp=1, assign=4, calls=3, max_depth=2\n";
}
