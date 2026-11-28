#include <algorithm>
#include <climits>
#include <vector>
using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int maxFactor = 0;
        int minPrice = INT_MAX;
        for (const auto& item : items) {
            maxFactor = max(maxFactor, item[0]);
            minPrice = min(minPrice, item[1]);
        }

        vector<int> freq(maxFactor + 1, 0);
        vector<int> multiples(maxFactor + 1, 0);
        for (const auto& item : items) ++freq[item[0]];

        for (int f = 1; f <= maxFactor; ++f) {
            if (!freq[f]) continue;
            for (int multiple = f; multiple <= maxFactor; multiple += f) {
                multiples[f] += freq[multiple];
            }
        }

        sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
            return a[1] < b[1];
        });

        long long remaining = budget;
        long long answer = 0;
        for (const auto& item : items) {
            long long price = item[1];
            if (price >= 2LL * minPrice) break;

            // All but the source itself are eligible as DISTINCT free item types.
            long long giftCapacity = multiples[item[0]] - 1LL;
            long long take = min(giftCapacity, remaining / price);
            answer += 2 * take;
            remaining -= take * price;
        }

        answer += remaining / minPrice;
        return static_cast<int>(answer);
    }
};
