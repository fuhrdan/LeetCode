#include <limits.h>

int minimumAverageDifference(int* nums, int numsSize) {
    long long total = 0;
    for (int i = 0; i < numsSize; ++i) {
        total += nums[i];
    }

    long long prefix = 0;
    long long bestDifference = LLONG_MAX;
    int bestIndex = 0;

    for (int i = 0; i < numsSize; i++) {
        prefix += nums[i];
        long long leftAverage = prefix / (i + 1);
        int rightCount = numsSize - i - 1;
        long long rightAverage = rightCount > 0
            ? (total - prefix) / rightCount
            : 0;

        long long difference = leftAverage - rightAverage;
        if (difference < 0) difference = -difference;

        // Strictly less preserves the smallest index on a tie.
        if (difference < bestDifference) {
            bestDifference = difference;
            bestIndex = i;
        }
    }
    return bestIndex;
}
