#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<unsigned int> prereq(n, 0);
        for (const auto& edge : edges)
            prereq[edge[1]] |= 1u << edge[0];

        unsigned int states = 1u << n;
        unsigned int full = states - 1;
        vector<int> dp(states, 0);

        for (unsigned int mask = 0; mask < full; ++mask) {
            if (mask != 0 && dp[mask] == 0)
                continue;

            int pos = __builtin_popcount(mask) + 1;
            unsigned int remaining = full ^ mask;

            while (remaining != 0) {
                unsigned int bit = remaining & -remaining;
                remaining ^= bit;
                int v = __builtin_ctz(bit);

                if ((mask & prereq[v]) != prereq[v])
                    continue;

                unsigned int next = mask | bit;
                dp[next] = max(dp[next], dp[mask] + score[v] * pos);
            }
        }

        return dp[full];
    }
};
