// LeetCode 3732: Maximum Product of Three Elements After One Replacement
// Time: O(n), extra space: O(1).
#include <vector>
using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long largest = 0;
        long long second = 0;

        for (int x : nums) {
            long long value = x;
            if (value < 0) value = -value;

            if (value >= largest) {
                second = largest;
                largest = value;
            } else if (value > second) {
                second = value;
            }
        }

        return largest * second * 100000LL;
    }
};
