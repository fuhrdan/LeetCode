impl Solution {
    pub fn max_profit(n: i32, edges: Vec<Vec<i32>>, score: Vec<i32>) -> i32 {
        let n = n as usize;
        let mut prereq = vec![0usize; n];

        for edge in &edges {
            prereq[edge[1] as usize] |= 1usize << (edge[0] as usize);
        }

        let states = 1usize << n;
        let full = states - 1;
        let mut dp = vec![0i32; states];

        for mask in 0..full {
            if mask != 0 && dp[mask] == 0 {
                continue;
            }

            let pos = mask.count_ones() as i32 + 1;
            let mut remaining = full ^ mask;

            while remaining != 0 {
                let v = remaining.trailing_zeros() as usize;
                let bit = 1usize << v;
                remaining ^= bit;

                if (mask & prereq[v]) != prereq[v] {
                    continue;
                }

                let next = mask | bit;
                let profit = dp[mask] + score[v] * pos;
                dp[next] = dp[next].max(profit);
            }
        }

        dp[full]
    }
}
