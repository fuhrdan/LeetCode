#include <stdlib.h>

/* LeetCode 2295: Replace Elements in an Array.
 * The map stores index + 1, leaving zero as the "not present" sentinel.
 * The returned array is the input nums, modified in place.
 */
int* arrayChange(int* nums, int numsSize, int** operations,
                 int operationsSize, int* operationsColSize,
                 int* returnSize) {
    (void)operationsColSize;
    *returnSize = numsSize;

    int* position = (int*)calloc(1000001, sizeof(int));
    if (position == NULL) {
        *returnSize = 0;
        return NULL;
    }

    for (int i = 0; i < numsSize; ++i) {
        position[nums[i]] = i + 1;
    }

    for (int i = 0; i < operationsSize; ++i) {
        int oldValue = operations[i][0];
        int newValue = operations[i][1];
        int storedIndex = position[oldValue];
        int index = storedIndex - 1;

        nums[index] = newValue;
        position[oldValue] = 0;
        position[newValue] = storedIndex;
    }

    free(position);
    return nums;
}
