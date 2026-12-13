#include <string.h>

// LeetCode 1844: Replace All Digits with Characters
// O(n) time and O(1) auxiliary space; modifies the supplied string.
char* replaceDigits(char* s) {
    const size_t n = strlen(s);
    for (size_t i = 1; i < n; i += 2) {
        s[i] = (char)(s[i - 1] + (s[i] - '0'));
    }
    return s;
}
