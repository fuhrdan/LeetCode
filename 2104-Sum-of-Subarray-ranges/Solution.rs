impl Solution {
    pub fn sub_array_ranges(nums: Vec<i32>) -> i64 {
        Self::sum_extremes(&nums, true)
            - Self::sum_extremes(&nums, false)
    }

    fn sum_extremes(nums: &[i32], maximum: bool) -> i64 {
        let n = nums.len();
        let mut stack: Vec<usize> = Vec::with_capacity(n);
        let mut total = 0i64;

        for i in 0..=n {
            while let Some(&mid) = stack.last() {
                let should_pop = i == n
                    || if maximum {
                        nums[mid] <= nums[i]
                    } else {
                        nums[mid] >= nums[i]
                    };

                if !should_pop {
                    break;
                }

                stack.pop();

                let left_count = match stack.last() {
                    Some(&left) => mid - left,
                    None => mid + 1,
                };

                total += i64::from(nums[mid])
                    * left_count as i64
                    * (i - mid) as i64;
            }

            if i < n {
                stack.push(i);
            }
        }

        total
    }
}
