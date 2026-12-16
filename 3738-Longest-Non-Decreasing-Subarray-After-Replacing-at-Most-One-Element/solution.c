int longestSubarray(int* nums, int numsSize) {
    int best = 1;
    int prevStart = 0;
    int start = 0;

    while (start < numsSize) {
        int end = start;

        // Find the current non-decreasing run.
        while (end + 1 < numsSize &&
               nums[end + 1] >= nums[end]) {
            end++;
        }

        int len = end - start + 1;

        // Extend the run by replacing an adjacent element.
        int extended = len + (len < numsSize);

        if (extended > best)
            best = extended;

        if (start > 0) {
            int leftLen = start - prevStart;

            // Replace the last element of the left run.
            int replaceLeft =
                leftLen == 1 ||
                nums[start - 2] <= nums[start];

            // Replace the first element of the right run.
            int replaceRight =
                len == 1 ||
                nums[start - 1] <= nums[start + 1];

            if (replaceLeft || replaceRight) {
                int combined = leftLen + len;

                if (combined > best)
                    best = combined;
            }
        }

        prevStart = start;
        start = end + 1;
    }

    return best;
}
