#pragma once
#include <algorithm>

// Bộ đếm riêng cho lệnh -DMS_SELF_TEST.
struct TestCounts {
    long long cmp = 0, assign = 0, calls = 0;
    int depth = 0, max_depth = 0;
};
inline TestCounts counts;
inline bool LE(int left, int right) {
    ++counts.cmp;
    return left <= right;
}
inline void SET(int& destination, int value) {
    ++counts.assign;
    destination = value;
}
struct Scope {
    Scope() {
        ++counts.calls;
        ++counts.depth;
        counts.max_depth = std::max(counts.max_depth, counts.depth);
    }
    ~Scope() { --counts.depth; }
};
