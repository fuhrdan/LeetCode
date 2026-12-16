#include <algorithm>
#include <vector>

class Solution {
public:
    int longestSubarray(std::vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int best = 1;
        int prevStart = 0;
        int start = 0;

        while (start < n) {
            int end = start;

            while (end + 1 < n && nums[end + 1] >= nums[end])
                ++end;

            int len = end - start + 1;
            best = std::max(best, len + (len < n));

            if (start > 0) {
                int leftLen = start - prevStart;
                bool replaceLeft =
                    leftLen == 1 || nums[start - 2] <= nums[start];
                bool replaceRight =
                    len == 1 || nums[start - 1] <= nums[start + 1];

                if (replaceLeft || replaceRight)
                    best = std::max(best, leftLen + len);
            }

            prevStart = start;
            start = end + 1;
        }

        return best;
    }
};
