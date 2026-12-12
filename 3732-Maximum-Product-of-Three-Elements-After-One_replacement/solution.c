// LeetCode 3732: Maximum Product of Three Elements After One Replacement
// Time: O(n), extra space: O(1).
// LeetCode C signature.
long long maxProduct(int* nums, int numsSize) {
    long long largest = 0;
    long long second = 0;

    for (int i = 0; i < numsSize; ++i) {
        long long value = nums[i];
        if (value < 0) value = -value;

        if (value >= largest) {
            second = largest;
            largest = value;
        } else if (value > second) {
            second = value;
        }
    }

    return largest * second * 100000LL;
}
