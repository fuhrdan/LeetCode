#include <limits.h>

long long minimumCost(int* nums, int numsSize,
                      int* cost, int costSize, int k) {
    int n = numsSize;
    (void)costSize;

    long long pn[1001] = {0};
    long long pc[1001] = {0};
    long long dp[1001];

    for (int i = 0; i < n; i++) {
        pn[i + 1] = pn[i] + nums[i];
        pc[i + 1] = pc[i] + cost[i];
    }

    dp[0] = 0;

    for (int i = 1; i <= n; i++) {
        dp[i] = LLONG_MAX;

        for (int j = 0; j < i; j++) {
            long long segmentCost =
                pn[i] * (pc[i] - pc[j]);

            long long penalty =
                (long long)k * (pc[n] - pc[j]);

            long long candidate =
                dp[j] + segmentCost + penalty;

            if (candidate < dp[i])
                dp[i] = candidate;
        }
    }

    return dp[n];
}