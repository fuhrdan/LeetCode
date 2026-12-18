impl Solution {
    pub fn minimum_cost(nums: Vec<i32>, cost: Vec<i32>, k: i32) -> i64 {
        let n = nums.len();
        let mut pn = vec![0i64; n + 1];
        let mut pc = vec![0i64; n + 1];
        let mut dp = vec![i64::MAX; n + 1];

        for i in 0..n {
            pn[i + 1] = pn[i] + i64::from(nums[i]);
            pc[i + 1] = pc[i] + i64::from(cost[i]);
        }

        dp[0] = 0;

        for i in 1..=n {
            let mut best = i64::MAX;

            for j in 0..i {
                let segment_cost = pn[i] * (pc[i] - pc[j]);
                let penalty = i64::from(k) * (pc[n] - pc[j]);
                best = best.min(dp[j] + segment_cost + penalty);
            }

            dp[i] = best;
        }

        dp[n]
    }
}
