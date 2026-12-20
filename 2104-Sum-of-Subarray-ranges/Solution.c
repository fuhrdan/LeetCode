#include <stdbool.h>

static long long sumExtremes(const int* nums, int n,
                             bool maximum) {
    int stack[1000];
    int top = 0;
    long long total = 0;

    for (int i = 0; i <= n; i++) {
        while (top > 0 &&
               (i == n ||
                (maximum
                 ? nums[stack[top - 1]] <= nums[i]
                 : nums[stack[top - 1]] >= nums[i]))) {

            int mid = stack[--top];
            int left = top > 0 ? stack[top - 1] : -1;

            total += (long long)nums[mid] *
                     (mid - left) * (i - mid);
        }

        if (i < n) {
            stack[top++] = i;
        }
    }

    return total;
}

long long subArrayRanges(int* nums, int numsSize) {
    return sumExtremes(nums, numsSize, true) -
           sumExtremes(nums, numsSize, false);
}