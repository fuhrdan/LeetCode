// LeetCode 3732: Maximum Product of Three Elements After One Replacement
// Time: O(n), extra space: O(1).
class Solution {
    public long maxProduct(int[] nums) {
        long largest = 0;
        long second = 0;

        for (int x : nums) {
            long value = Math.abs((long) x);
            if (value >= largest) {
                second = largest;
                largest = value;
            } else if (value > second) {
                second = value;
            }
        }

        return largest * second * 100000L;
    }
}
