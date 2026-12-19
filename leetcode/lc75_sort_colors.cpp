// LeetCode 75. Sort Colors - https://leetcode.com/problems/sort-colors/
// Ý tưởng: một lần phân hoạch 3 nhánh (Dijkstra, giống QS6) quanh chốt = 1.
//   [0, lt)      toàn số 0
//   [lt, cur)    toàn số 1
//   (gt, n-1]    toàn số 2
//   [cur, gt]    chưa xét
// Mỗi bước hoặc tăng cur, hoặc giảm gt, nên vòng lặp chạy tối đa n lần: thời gian O(n), bộ nhớ O(1).
// Khi nộp lên LeetCode: chỉ dán phần class Solution (bỏ phần LOCAL_TEST).
// Mã được soạn với sự hỗ trợ của Claude (Anthropic); TV2 đọc, chạy và ghi nguồn vào TLTK.
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    void sortColors(vector<int>& nums) {
        int lt = 0, cur = 0, gt = static_cast<int>(nums.size()) - 1;
        while (cur <= gt) {
            if (nums[cur] < 1) {          // số 0: đưa về vùng trái
                swap(nums[lt], nums[cur]);
                ++lt;
                ++cur;
            } else if (nums[cur] > 1) {   // số 2: đưa ra cuối, chưa tăng cur vì số mới đổi vào chưa xét
                swap(nums[cur], nums[gt]);
                --gt;
            } else {                      // số 1: đã đúng vùng giữa
                ++cur;
            }
        }
    }
};

#ifdef LOCAL_TEST
#include <algorithm>
#include <iostream>
#include <random>
int main() {
    std::mt19937 rng(75);
    for (int t = 0; t < 10000; ++t) {
        vector<int> a(rng() % 301);  // Ràng buộc đề: 1 <= n <= 300 (thêm n = 0 để thử biên)
        for (int& x : a) x = static_cast<int>(rng() % 3);
        vector<int> expected = a;
        sort(expected.begin(), expected.end());
        Solution().sortColors(a);
        if (a != expected) { std::cout << "FAIL\n"; return 1; }
    }
    vector<int> sample = {2, 0, 2, 1, 1, 0};  // Ví dụ 1 của đề, kết quả mong đợi 0 0 1 1 2 2
    Solution().sortColors(sample);
    for (int x : sample) std::cout << x << ' ';
    std::cout << "\nLC75: PASS 10000 mang ngau nhien\n";
    return 0;
}
#endif
