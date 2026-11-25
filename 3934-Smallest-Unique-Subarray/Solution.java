import java.util.Arrays;

class Solution {
    public int smallestUniqueSubarray(int[] nums) {
        final int n = nums.length;
        if (n == 1) return 1;
        int maximum = 0;
        for (int value : nums) maximum = Math.max(maximum, value);

        int[] sa = new int[n];
        int[] buffer = new int[n];
        int[] ranks = Arrays.copyOf(nums, n);
        int[] nextRanks = new int[n];
        int[] count = new int[Math.max(maximum, n) + 2];
        for (int i = 0; i < n; ++i) sa[i] = i;
        int classes = maximum; // Zero denotes a position beyond the array.

        for (int width = 1; width < n; width *= 2) {
            // Stable counting sort by the second rank.
            Arrays.fill(count, 0, classes + 1, 0);
            for (int at : sa) ++count[at + width < n ? ranks[at + width] : 0];
            int sum = 0;
            for (int key = 0; key <= classes; ++key) {
                int frequency = count[key];
                count[key] = sum;
                sum += frequency;
            }
            for (int at : sa) {
                int key = at + width < n ? ranks[at + width] : 0;
                buffer[count[key]++] = at;
            }

            // Stable counting sort by the first rank.
            Arrays.fill(count, 0, classes + 1, 0);
            for (int at : buffer) ++count[ranks[at]];
            sum = 0;
            for (int key = 0; key <= classes; ++key) {
                int frequency = count[key];
                count[key] = sum;
                sum += frequency;
            }
            for (int at : buffer) sa[count[ranks[at]]++] = at;

            int distinct = 1;
            nextRanks[sa[0]] = distinct;
            for (int i = 1; i < n; ++i) {
                int a = sa[i - 1], b = sa[i];
                int secondA = a + width < n ? ranks[a + width] : 0;
                int secondB = b + width < n ? ranks[b + width] : 0;
                if (ranks[a] != ranks[b] || secondA != secondB) ++distinct;
                nextRanks[b] = distinct;
            }
            int[] swap = ranks;
            ranks = nextRanks;
            nextRanks = swap;
            classes = distinct;
            if (classes == n) break;
        }

        int[] inverse = new int[n];
        int[] lcp = new int[n];
        for (int r = 0; r < n; ++r) inverse[sa[r]] = r;
        int matched = 0;
        for (int i = 0; i < n; ++i) {
            int r = inverse[i];
            if (r == 0) {
                matched = 0;
                continue;
            }
            int j = sa[r - 1];
            while (i + matched < n && j + matched < n &&
                   nums[i + matched] == nums[j + matched]) ++matched;
            lcp[r] = matched;
            if (matched > 0) --matched;
        }

        int answer = n;
        for (int r = 0; r < n; ++r) {
            int longestShared = lcp[r];
            if (r + 1 < n) longestShared = Math.max(longestShared, lcp[r + 1]);
            int needed = longestShared + 1;
            if (needed <= n - sa[r]) answer = Math.min(answer, needed);
        }
        return answer;
    }
}
