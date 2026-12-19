// LeetCode 215. Kth Largest Element in an Array
// https://leetcode.com/problems/kth-largest-element-in-an-array/
// Ý tưởng: QuickSelect chốt ngẫu nhiên. Phần tử lớn thứ k là phần tử đứng ở chỉ số n-k
// sau khi sắp xếp tăng dần. Mỗi vòng phân hoạch đoạn [lo, hi] rồi CHỈ đi tiếp vào
// nhánh chứa chỉ số n-k (khác QuickSort phải đi cả hai nhánh).
//
// Vì sao dùng phân hoạch 3 nhánh: LeetCode có test gần 10^5 phần tử bằng nhau. Với Lomuto,
// mọi phần tử bằng chốt dồn về một phía nên mỗi vòng chỉ loại được 1 phần tử -> O(n^2),
// dễ bị Time Limit Exceeded (giống QS2/QS3 trên dữ liệu dup của nhóm). 3 nhánh gom cả
// vùng bằng chốt và dừng ngay nếu n-k rơi vào vùng đó.
//
// Độ phức tạp: trung bình O(n) (kỳ vọng n + n/2 + n/4 + ... <= 2n theo cỡ đoạn), xấu nhất O(n^2)
// khi chốt ngẫu nhiên luôn rơi vào biên (xác suất rất nhỏ). Bộ nhớ O(1) vì viết bằng vòng lặp.
// Khi nộp lên LeetCode: chỉ dán phần class Solution (bỏ phần LOCAL_TEST).
// Mã được soạn với sự hỗ trợ của Claude (Anthropic); TV2 đọc, chạy và ghi nguồn vào TLTK.
#include <random>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        mt19937 rng(215);
        const int target = static_cast<int>(nums.size()) - k;  // chỉ số trong mảng tăng dần
        int lo = 0, hi = static_cast<int>(nums.size()) - 1;
        while (true) {
            uniform_int_distribution<int> pick(lo, hi);
            const int pivot = nums[pick(rng)];
            // Phân hoạch 3 nhánh: [lo, lt) < pivot, [lt, gt] == pivot, (gt, hi] > pivot
            int lt = lo, cur = lo, gt = hi;
            while (cur <= gt) {
                if (nums[cur] < pivot) swap(nums[lt++], nums[cur++]);
                else if (nums[cur] > pivot) swap(nums[cur], nums[gt--]);
                else ++cur;
            }
            if (target < lt) hi = lt - 1;        // đáp án ở nhánh nhỏ hơn chốt
            else if (target > gt) lo = gt + 1;   // đáp án ở nhánh lớn hơn chốt
            else return pivot;                   // target nằm trong vùng bằng chốt
        }
    }
};

#ifdef LOCAL_TEST
#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
int main() {
    std::mt19937 rng(2026);
    for (int t = 0; t < 10000; ++t) {
        const int n = 1 + static_cast<int>(rng() % 200);
        vector<int> a(n);
        const int range = t % 3 == 0 ? 3 : 20001;  // một phần ba số mảng có rất nhiều giá trị trùng
        for (int& x : a) x = static_cast<int>(rng() % range) - range / 2;
        const int k = 1 + static_cast<int>(rng() % n);
        vector<int> sorted = a;
        sort(sorted.begin(), sorted.end(), std::greater<int>());
        if (Solution().findKthLargest(a, k) != sorted[k - 1]) { std::cout << "FAIL\n"; return 1; }
    }
    vector<int> ex1 = {3, 2, 1, 5, 6, 4};
    vector<int> ex2 = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    std::cout << "Vi du 1 (mong doi 5): " << Solution().findKthLargest(ex1, 2) << '\n';
    std::cout << "Vi du 2 (mong doi 4): " << Solution().findKthLargest(ex2, 4) << '\n';

    // Ca dễ gây TLE: 100000 phần tử bằng nhau và mảng đã sắp xếp.
    for (int kind = 0; kind < 2; ++kind) {
        vector<int> big(100000, 1);
        if (kind == 1) for (int t = 0; t < 100000; ++t) big[t] = t;
        const auto s = std::chrono::steady_clock::now();
        const int ans = Solution().findKthLargest(big, 50000);
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - s).count();
        std::cout << (kind ? "100000 so da sap xep" : "100000 so bang nhau") << ": ket qua " << ans
                  << ", " << ms << " ms\n";
    }
    std::cout << "LC215: PASS 10000 mang ngau nhien\n";
    return 0;
}
#endif
