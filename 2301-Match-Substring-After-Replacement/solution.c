#include <stdbool.h>
#include <string.h>

// LeetCode 2301: Match Substring After Replacement.
// Mappings are directed, and each character may be replaced at most once.
bool matchReplacement(char *s, char *sub,
                      char **mappings, int mappingsSize,
                      int *mappingsColSize) {
    (void)mappingsColSize;
    bool allowed[128][128] = {{false}};

    for (int i = 0; i < mappingsSize; ++i) {
        unsigned char from = (unsigned char)mappings[i][0];
        unsigned char to = (unsigned char)mappings[i][1];
        allowed[from][to] = true;
    }

    int n = (int)strlen(s);
    int m = (int)strlen(sub);
    for (int start = 0; start <= n - m; ++start) {
        int j = 0;
        while (j < m) {
            unsigned char from = (unsigned char)sub[j];
            unsigned char to = (unsigned char)s[start + j];
            if (from != to && !allowed[from][to]) {
                break;
            }
            ++j;
        }
        if (j == m) {
            return true;
        }
    }
    return false;
}
