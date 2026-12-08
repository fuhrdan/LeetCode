#include <climits>
#include <vector>
using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        long long total = 0;
        for (int value : nums) total += value;

        long long prefix = 0;
        long long bestDifference = LLONG_MAX;
        int bestIndex = 0;

        for (int i = 0; i < n; ++i) {
            prefix += nums[i];
            long long leftAverage = prefix / (i + 1);
            int rightCount = n - i - 1;
            long long rightAverage = rightCount > 0
                ? (total - prefix) / rightCount
                : 0;

            long long difference = leftAverage - rightAverage;
            if (difference < 0) difference = -difference;

            // Never replace an equal difference: choose the earliest index.
            if (difference < bestDifference) {
                bestDifference = difference;
                bestIndex = i;
            }
        }
        return bestIndex;
    }
};
