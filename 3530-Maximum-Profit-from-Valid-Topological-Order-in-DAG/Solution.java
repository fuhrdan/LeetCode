class Solution {
    public int maxProfit(int n, int[][] edges, int[] score) {
        int[] prereq = new int[n];
        for (int[] edge : edges)
            prereq[edge[1]] |= 1 << edge[0];

        int states = 1 << n;
        int full = states - 1;
        int[] dp = new int[states];

        for (int mask = 0; mask < full; ++mask) {
            if (mask != 0 && dp[mask] == 0)
                continue;

            int pos = Integer.bitCount(mask) + 1;
            int remaining = full ^ mask;

            while (remaining != 0) {
                int bit = remaining & -remaining;
                remaining ^= bit;
                int v = Integer.numberOfTrailingZeros(bit);

                if ((mask & prereq[v]) != prereq[v])
                    continue;

                int next = mask | bit;
                dp[next] = Math.max(dp[next], dp[mask] + score[v] * pos);
            }
        }

        return dp[full];
    }
}
