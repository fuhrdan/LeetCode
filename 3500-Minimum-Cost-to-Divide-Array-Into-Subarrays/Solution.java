class Solution {
    public long minimumCost(int[] nums, int[] cost, int k) {
        int n = nums.length;
        long[] pn = new long[n + 1];
        long[] pc = new long[n + 1];
        long[] dp = new long[n + 1];

        for (int i = 0; i < n; i++) {
            pn[i + 1] = pn[i] + nums[i];
            pc[i + 1] = pc[i] + cost[i];
        }

        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            dp[i] = Long.MAX_VALUE;

            for (int j = 0; j < i; j++) {
                long segmentCost = pn[i] * (pc[i] - pc[j]);
                long penalty = (long) k * (pc[n] - pc[j]);
                dp[i] = Math.min(dp[i], dp[j] + segmentCost + penalty);
            }
        }

        return dp[n];
    }
}
