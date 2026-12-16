class Solution {
    public int longestSubarray(int[] nums) {
        int n = nums.length;
        int best = 1;
        int prevStart = 0;
        int start = 0;

        while (start < n) {
            int end = start;

            while (end + 1 < n && nums[end + 1] >= nums[end])
                end++;

            int len = end - start + 1;
            best = Math.max(best, len + (len < n ? 1 : 0));

            if (start > 0) {
                int leftLen = start - prevStart;
                boolean replaceLeft =
                    leftLen == 1 || nums[start - 2] <= nums[start];
                boolean replaceRight =
                    len == 1 || nums[start - 1] <= nums[start + 1];

                if (replaceLeft || replaceRight)
                    best = Math.max(best, leftLen + len);
            }

            prevStart = start;
            start = end + 1;
        }

        return best;
    }
}
