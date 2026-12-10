#include <stdlib.h>
#include <string.h>

// LeetCode 402: the returned string is heap-allocated.
// The caller owns it; LeetCode will free it after checking the result.
char* removeKdigits(char* num, int k) {
    size_t n = strlen(num);
    char* stack = (char*)malloc(n + 1);
    if (stack == NULL) return NULL;

    size_t size = 0;
    for (size_t i = 0; i < n; ++i) {
        while (k > 0 && size > 0 && stack[size - 1] > num[i]) {
            --size;
            --k;
        }
        stack[size++] = num[i];
    }

    // A nondecreasing suffix must be shortened from the right.
    size -= (size_t)k;

    // Strip leading zeros only after all k digits have been removed.
    size_t start = 0;
    while (start < size && stack[start] == '0') ++start;

    if (start == size) {
        stack[0] = '0';
        stack[1] = '\0';
    } else {
        memmove(stack, stack + start, size - start);
        stack[size - start] = '\0';
    }
    return stack;
}
