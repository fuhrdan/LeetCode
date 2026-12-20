#include <vector>

class Solution {
    static long long sumExtremes(const std::vector<int>& nums,
                                 bool maximum) {
        int n = static_cast<int>(nums.size());
        std::vector<int> stack;
        stack.reserve(n);
        long long total = 0;

        for (int i = 0; i <= n; ++i) {
            while (!stack.empty() &&
                   (i == n ||
                    (maximum ? nums[stack.back()] <= nums[i]
                             : nums[stack.back()] >= nums[i]))) {
                int mid = stack.back();
                stack.pop_back();
                int left = stack.empty() ? -1 : stack.back();

                total += static_cast<long long>(nums[mid]) *
                         (mid - left) * (i - mid);
            }

            if (i < n) {
                stack.push_back(i);
            }
        }

        return total;
    }

public:
    long long subArrayRanges(std::vector<int>& nums) {
        return sumExtremes(nums, true) - sumExtremes(nums, false);
    }
};
