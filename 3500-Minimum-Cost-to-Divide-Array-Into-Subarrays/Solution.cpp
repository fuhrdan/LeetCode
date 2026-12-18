#include <algorithm>
#include <climits>
#include <vector>

class Solution {
public:
    long long minimumCost(std::vector<int>& nums,
                          std::vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        std::vector<long long> pn(n + 1, 0), pc(n + 1, 0);
        std::vector<long long> dp(n + 1, LLONG_MAX);

        for (int i = 0; i < n; ++i) {
            pn[i + 1] = pn[i] + nums[i];
            pc[i + 1] = pc[i] + cost[i];
        }

        dp[0] = 0;

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long segmentCost = pn[i] * (pc[i] - pc[j]);
                long long penalty = static_cast<long long>(k) * (pc[n] - pc[j]);
                dp[i] = std::min(dp[i], dp[j] + segmentCost + penalty);
            }
        }

        return dp[n];
    }
};
