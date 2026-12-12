// LeetCode 3732: Maximum Product of Three Elements After One Replacement
// Time: O(n), extra space: O(1).
impl Solution {
    pub fn max_product(nums: Vec<i32>) -> i64 {
        let mut largest: i64 = 0;
        let mut second: i64 = 0;

        for x in nums {
            let value = (x as i64).abs();
            if value >= largest {
                second = largest;
                largest = value;
            } else if value > second {
                second = value;
            }
        }

        largest * second * 100_000
    }
}
