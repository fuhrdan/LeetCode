#include <algorithm>
#include <vector>
using namespace std;

class Solution {
    static int primeMask(int value) {
        int mask = 0;
        if (value % 2 == 0) mask |= 1;
        if (value % 3 == 0) mask |= 2;
        if (value % 5 == 0) mask |= 4;
        if (value % 7 == 0) mask |= 8;
        return mask;
    }

public:
    int maxLength(vector<int>& nums) {
        int left = 0, used = 0, best = 2;
        for (int right = 0; right < static_cast<int>(nums.size()); ++right) {
            int mask = primeMask(nums[right]);
            while ((used & mask) != 0) {
                used &= ~primeMask(nums[left++]);
            }
            used |= mask;
            best = max(best, right - left + 1);
        }
        return best;
    }
};
