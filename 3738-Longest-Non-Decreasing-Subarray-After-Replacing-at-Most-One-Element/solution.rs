impl Solution {
    pub fn longest_subarray(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut best: usize = 1;
        let mut prev_start: usize = 0;
        let mut start: usize = 0;

        while start < n {
            let mut end = start;

            while end + 1 < n && nums[end + 1] >= nums[end] {
                end += 1;
            }

            let len = end - start + 1;
            let extended = len + if len < n { 1 } else { 0 };
            best = best.max(extended);

            if start > 0 {
                let left_len = start - prev_start;
                let replace_left =
                    left_len == 1 || nums[start - 2] <= nums[start];
                let replace_right =
                    len == 1 || nums[start - 1] <= nums[start + 1];

                if replace_left || replace_right {
                    best = best.max(left_len + len);
                }
            }

            prev_start = start;
            start = end + 1;
        }

        best as i32
    }
}
