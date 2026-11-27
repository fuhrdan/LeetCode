using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> frees(n, 0);
        
        // Precompute free items
        for (int i = 0; i < n; ++i) {
            int fac_i = items[i][0];
            for (int j = 0; j < n; ++j) {
                if (i != j && items[j][0] % fac_i == 0) {
                    frees[i]++;
                }
            }
        }
        
        vector<int> dp(budget + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            int cost = items[i][1];
            int bonus = frees[i];
            
            // 0/1 Knapsack layer for the initial item purchase + free items
            for (int j = budget; j >= cost; --j) {
                dp[j] = max(dp[j], dp[j - cost] + 1 + bonus);
            }
            
            // Unbounded Knapsack layer for any extra copies of this item
            for (int j = cost; j <= budget; ++j) {
                dp[j] = max(dp[j], dp[j - cost] + 1);
            }
        }
        
        return dp[budget];
    }
};