#include "../src/common.h"
#include <climits>
#include <iostream>
#include <random>

void sort_HS(std::vector<int>&, unsigned);

bool check(const std::vector<int>& a) {
    const Result result = run(sort_HS, a, 0);
    return result.ok && result.calls == 0 && result.max_depth == 0;
}

int main() {
    const std::vector<std::vector<int>> cases = {
        {}, {9}, {2, 1}, {1, 2}, {4, 4, 4, 4}, {1, 2, 3, 4, 5},
        {6, 5, 4, 3, 2, 1}, {INT_MAX, 0, INT_MIN, 0}
    };
    for (const auto& a : cases) {
        if (!check(a)) {
            std::cerr << "FAIL: edge case, n=" << a.size() << '\n';
            return 1;
        }
    }
    std::mt19937 rng(25);
    for (int i = 0; i < 1000; ++i) {
        std::vector<int> a(rng() % 51);
        for (int& value : a) value = static_cast<int>(rng() % 101) - 50;
        if (!check(a)) {
            std::cerr << "FAIL: seed=25, test=" << i << '\n';
            return 1;
        }
    }
    const Result result = run(sort_HS, {2, 1}, 0);
    if (result.cmp != 1 || result.assign != 3) {
        std::cerr << "FAIL: counters\n";
        return 1;
    }
    std::cout << "PASS HS: 1000 random arrays + 8 edge cases\n"
              << "[2,1]: cmp=1, assign=3, calls=0, max_depth=0\n";
}
