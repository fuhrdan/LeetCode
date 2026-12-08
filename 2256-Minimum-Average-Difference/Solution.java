class Solution {
    public int minimumAverageDifference(int[] nums) {
        int n = nums.length;
        long total = 0;
        for (int value : nums) total += value;

        long prefix = 0;
        long bestDifference = Long.MAX_VALUE;
        int bestIndex = 0;

        for (int i = 0; i < n; i++) {
            prefix += nums[i];
            long leftAverage = prefix / (i + 1);
            int rightCount = n - i - 1;
            long rightAverage = rightCount > 0
                    ? (total - prefix) / rightCount
                    : 0;

            long difference = Math.abs(leftAverage - rightAverage);
            // Strict comparison gives the smallest index on ties.
            if (difference < bestDifference) {
                bestDifference = difference;
                bestIndex = i;
            }
        }
        return bestIndex;
    }
}
