#include <stdlib.h>

/*
 * Return a malloc-allocated array; the caller frees it.
 */
int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    int on[101] = {0};
    *returnSize = 0;

    for (int i = 0; i < bulbsSize; ++i) {
        on[bulbs[i]] ^= 1;
    }

    int* result = malloc((size_t)bulbsSize * sizeof(*result));
    if (result == NULL) {
        return NULL;
    }

    for (int b = 1; b <= 100; ++b) {
        if (on[b]) {
            result[(*returnSize)++] = b;
        }
    }

    return result;
}
