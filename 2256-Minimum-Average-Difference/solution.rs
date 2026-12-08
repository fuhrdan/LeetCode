impl Solution {
    pub fn minimum_average_difference(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        // Max possible sum is 100000 * 100000 = 10^10.
        let total: i64 = nums.iter().map(|&value| i64::from(value)).sum();

        let mut prefix: i64 = 0;
        let mut best_difference = i64::MAX;
        let mut best_index: i32 = 0;

        for (i, &value) in nums.iter().enumerate() {
            prefix += i64::from(value);
            let left_average = prefix / (i as i64 + 1);
            let right_count = n - i - 1;
            let right_average = if right_count > 0 {
                (total - prefix) / right_count as i64
            } else {
                0
            };

            let difference = (left_average - right_average).abs();
            // Strict comparison keeps the first minimum.
            if difference < best_difference {
                best_difference = difference;
                best_index = i as i32;
            }
        }
        best_index
    }
}
