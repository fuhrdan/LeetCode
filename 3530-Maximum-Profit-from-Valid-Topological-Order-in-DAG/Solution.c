int maxProfit(int n, int** edges, int edgesSize, int* edgesColSize, int* score, int scoreSize) {
    (void)edgesColSize;
    (void)scoreSize;

    unsigned int prereq[22] = {0};

    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];

        prereq[v] |= 1u << u;
    }

    unsigned int states = 1u << n;
    unsigned int full = states - 1;

    int* dp = calloc(states, sizeof(int));

    if (dp == NULL)
        return -1;

    for (unsigned int mask = 0; mask < full; mask++) {
        // Skip unreachable states.
        if (mask != 0 && dp[mask] == 0)
            continue;

        int pos = __builtin_popcount(mask) + 1;

        unsigned int remaining = full ^ mask;

        while (remaining != 0) {
            unsigned int bit = remaining & -remaining;
            remaining ^= bit;

            int v = __builtin_ctz(bit);

            // All prerequisites must already be processed.
            if ((mask & prereq[v]) != prereq[v])
                continue;

            unsigned int next = mask | bit;
            int profit = dp[mask] + score[v] * pos;

            if (profit > dp[next])
                dp[next] = profit;
        }
    }

    int answer = dp[full];

    free(dp);
    return answer;
}