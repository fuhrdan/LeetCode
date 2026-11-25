#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        if (n == 1) return 1;
        const int maximum = *max_element(nums.begin(), nums.end());

        vector<int> sa(n), buffer(n), ranks(nums.begin(), nums.end());
        vector<int> nextRanks(n), count(max(maximum, n) + 2);
        iota(sa.begin(), sa.end(), 0);
        int classes = maximum; // Rank 0 represents past-the-end.

        for (int width = 1; width < n; width *= 2) {
            fill_n(count.begin(), min(classes + 1, static_cast<int>(count.size())), 0);
            for (int at : sa) ++count[at + width < n ? ranks[at + width] : 0];
            int sum = 0;
            for (int key = 0; key <= classes; key++) {
                int frequency = count[key];
                count[key] = sum;
                sum += frequency;
            }
            for (int at : sa) {
                int key = at + width < n ? ranks[at + width] : 0;
                buffer[count[key]++] = at;
            }

            fill_n(count.begin(), min(classes + 1, static_cast<int>(count.size())), 0);
            for (int at : buffer) count[ranks[at]]++;
            sum = 0;
            for (int key = 0; key <= classes; key++) {
                int frequency = count[key];
                count[key] = sum;
                sum += frequency;
            }
            for (int at : buffer) sa[count[ranks[at]]++] = at;

            int distinct = 1;
            nextRanks[sa[0]] = distinct;
            for (int i = 1; i < n; i++) {
                int a = sa[i - 1], b = sa[i];
                int secondA = a + width < n ? ranks[a + width] : 0;
                int secondB = b + width < n ? ranks[b + width] : 0;
                if (ranks[a] != ranks[b] || secondA != secondB) ++distinct;
                nextRanks[b] = distinct;
            }
            ranks.swap(nextRanks);
            classes = distinct;
            if (classes == n) break;
        }

        vector<int> inverse(n), lcp(n, 0);
        for (int r = 0; r < n; r++) inverse[sa[r]] = r;
        int matched = 0;
        for (int i = 0; i < n; i++) {
            int r = inverse[i];
            if (r == 0) {
                matched = 0;
                continue;
            }
            int j = sa[r - 1];
            while (i + matched < n && j + matched < n &&
                   nums[i + matched] == nums[j + matched]) ++matched;
            lcp[r] = matched;
            if (matched > 0) matched--;
        }

        int answer = n;
        for (int r = 0; r < n; r++) {
            int longestShared = lcp[r];
            if (r + 1 < n) longestShared = max(longestShared, lcp[r + 1]);
            int needed = longestShared + 1;
            if (needed <= n - sa[r]) answer = min(answer, needed);
        }
        return answer;
    }
};
