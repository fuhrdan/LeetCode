class Solution {
    private static int primeMask(int value) {
        int mask = 0;
        if (value % 2 == 0) mask |= 1;
        if (value % 3 == 0) mask |= 2;
        if (value % 5 == 0) mask |= 4;
        if (value % 7 == 0) mask |= 8;
        return mask;
    }

    public int maxLength(int[] nums) {
        int left = 0;
        int used = 0;
        int best = 2;

        for (int right = 0; right < nums.length; ++right) {
            int mask = primeMask(nums[right]);
            while ((used & mask) != 0) {
                used &= ~primeMask(nums[left++]);
            }
            used |= mask;
            best = Math.max(best, right - left + 1);
        }
        return best;
    }
}
