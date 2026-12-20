class Solution {
    private long sumExtremes(int[] nums, boolean maximum) {
        int n = nums.length;
        int[] stack = new int[n];
        int top = 0;
        long total = 0;

        for (int i = 0; i <= n; i++) {
            while (top > 0 &&
                   (i == n ||
                    (maximum ? nums[stack[top - 1]] <= nums[i]
                             : nums[stack[top - 1]] >= nums[i]))) {
                int mid = stack[--top];
                int left = top > 0 ? stack[top - 1] : -1;

                total += (long) nums[mid] *
                         (mid - left) * (i - mid);
            }

            if (i < n) {
                stack[top++] = i;
            }
        }

        return total;
    }

    public long subArrayRanges(int[] nums) {
        return sumExtremes(nums, true) - sumExtremes(nums, false);
    }
}
