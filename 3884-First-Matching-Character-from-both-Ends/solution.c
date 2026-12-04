#include <string.h>

// LeetCode 3884: First Matching Character From Both Ends.
int firstMatchingIndex(char* s) {
    int n = (int)strlen(s);
    for (int i = 0; i < (n + 1) / 2; ++i) {
        if (s[i] == s[n - i - 1]) {
            return i;
        }
    }
    return -1;
}
