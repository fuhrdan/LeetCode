impl Solution {
    fn prime_mask(value: i32) -> u8 {
        let mut mask = 0u8;
        if value % 2 == 0 { mask |= 1; }
        if value % 3 == 0 { mask |= 2; }
        if value % 5 == 0 { mask |= 4; }
        if value % 7 == 0 { mask |= 8; }
        mask
    }

    pub fn max_length(nums: Vec<i32>) -> i32 {
        let mut left = 0usize;
        let mut used = 0u8;
        let mut best = 2i32;

        for right in 0..nums.len() {
            let mask = Self::prime_mask(nums[right]);
            while (used & mask) != 0 {
                used &= !Self::prime_mask(nums[left]);
                left += 1;
            }
            used |= mask;
            best = best.max((right - left + 1) as i32);
        }
        best
    }
}
