#include <stddef.h>

// nums[i] is in [1, 10], so only the primes 2, 3, 5, and 7 matter.
static int prime_mask(int value) {
    int mask = 0;
    if (value % 2 == 0) mask |= 1;
    if (value % 3 == 0) mask |= 2;
    if (value % 5 == 0) mask |= 4;
    if (value % 7 == 0) mask |= 8;
    return mask;
}

int maxLength(int* nums, int numsSize) {
    int left = 0;
    int used = 0;
    int best = 2;  // Any two positive integers satisfy product = gcd * lcm.

    for (int right = 0; right < numsSize; ++right) {
        int mask = prime_mask(nums[right]);

        // Maintain a window in which no prime divides two elements.
        while ((used & mask) != 0) {
            used &= ~prime_mask(nums[left]);
            ++left;
        }
        used |= mask;

        int length = right - left + 1;
        if (length > best) best = length;
    }
    return best;
}
