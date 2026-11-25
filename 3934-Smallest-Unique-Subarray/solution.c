#include <stdlib.h>
#include <string.h>

/* LeetCode 3934: O(n log n + max(nums)) time, O(n + max(nums)) space. */
int smallestUniqueSubarray(int *nums, int numsSize) {
    int n = numsSize;
    if (n == 1) return 1;

    int maximum = 0;
    for (int i = 0; i < n; ++i) {
        if (nums[i] > maximum) maximum = nums[i];
    }
    int countSize = (maximum > n ? maximum : n) + 2;

    int *sa = malloc((size_t)n * sizeof(int));
    int *buffer = malloc((size_t)n * sizeof(int));
    int *rank = malloc((size_t)n * sizeof(int));
    int *nextRank = malloc((size_t)n * sizeof(int));
    int *count = calloc((size_t)countSize, sizeof(int));
    int *inverse = malloc((size_t)n * sizeof(int));
    int *lcp = calloc((size_t)n, sizeof(int));
    if (!sa || !buffer || !rank || !nextRank || !count || !inverse || !lcp) {
        free(sa); free(buffer); free(rank); free(nextRank);
        free(count); free(inverse); free(lcp);
        return n;
    }

    for (int i = 0; i < n; ++i) {
        sa[i] = i;
        rank[i] = nums[i];
    }
    int classes = maximum;  /* Rank 0 is reserved for the empty suffix. */

    for (int width = 1; width < n; width *= 2) {
        /* Stable sort by the second half of the rank pair. */
        memset(count, 0, (size_t)(classes + 1) * sizeof(int));
        for (int i = 0; i < n; ++i) {
            int at = sa[i] + width;
            ++count[at < n ? rank[at] : 0];
        }
        int sum = 0;
        for (int key = 0; key <= classes; ++key) {
            int frequency = count[key];
            count[key] = sum;
            sum += frequency;
        }
        for (int i = 0; i < n; ++i) {
            int at = sa[i] + width;
            int key = at < n ? rank[at] : 0;
            buffer[count[key]++] = sa[i];
        }

        /* Stable sort by the first half. Both halves are now sorted. */
        memset(count, 0, (size_t)(classes + 1) * sizeof(int));
        for (int i = 0; i < n; ++i) ++count[rank[buffer[i]]];
        sum = 0;
        for (int key = 0; key <= classes; ++key) {
            int frequency = count[key];
            count[key] = sum;
            sum += frequency;
        }
        for (int i = 0; i < n; ++i) {
            int at = buffer[i];
            sa[count[rank[at]]++] = at;
        }

        int distinct = 1;
        nextRank[sa[0]] = distinct;
        for (int i = 1; i < n; ++i) {
            int a = sa[i - 1], b = sa[i];
            int a2 = a + width < n ? rank[a + width] : 0;
            int b2 = b + width < n ? rank[b + width] : 0;
            if (rank[a] != rank[b] || a2 != b2) ++distinct;
            nextRank[b] = distinct;
        }
        int *swap = rank;
        rank = nextRank;
        nextRank = swap;
        classes = distinct;
        if (classes == n) break;
    }

    for (int i = 0; i < n; ++i) inverse[sa[i]] = i;
    /* Kasai algorithm: lcp[r] = LCP of suffixes sa[r-1] and sa[r]. */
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
        if (r + 1 < n && lcp[r + 1] > longestShared)
            longestShared = lcp[r + 1];
        int need = longestShared + 1;
        if (need <= n - sa[r] && need < answer) answer = need;
    }

    free(sa); free(buffer); free(rank); free(nextRank);
    free(count); free(inverse); free(lcp);
    return answer;
}
