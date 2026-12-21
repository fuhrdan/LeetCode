#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define OFFSET 999
#define WIDTH 1999

typedef struct {
    const char* a;
    const char* b;
    int n;
    int m;
    unsigned char* seen;
} State;

static bool isDigit(char c) {
    return c >= '1' && c <= '9';
}

static bool dfs(State* s, int i, int j, int diff) {
    if (i == s->n && j == s->m)
        return diff == 0;

    size_t index =
        ((size_t)i * (s->m + 1) + j) * WIDTH
        + (diff + OFFSET);

    if (s->seen[index])
        return false;

    s->seen[index] = 1;

    // Decode a number from s1.
    if (diff <= 0) {
        int value = 0;

        for (int p = i;
             p < s->n && isDigit(s->a[p]); p++) {
            value = value * 10 + s->a[p] - '0';

            if (dfs(s, p + 1, j, diff + value))
                return true;
        }
    }

    // Decode a number from s2.
    if (diff >= 0) {
        int value = 0;

        for (int p = j;
             p < s->m && isDigit(s->b[p]); p++) {
            value = value * 10 + s->b[p] - '0';

            if (dfs(s, i, p + 1, diff - value))
                return true;
        }
    }

    // Match a literal against an unmatched wildcard.
    if (diff < 0 && i < s->n &&
        !isDigit(s->a[i])) {
        if (dfs(s, i + 1, j, diff + 1))
            return true;
    }

    if (diff > 0 && j < s->m &&
        !isDigit(s->b[j])) {
        if (dfs(s, i, j + 1, diff - 1))
            return true;
    }

    // Match two literal characters.
    if (diff == 0 && i < s->n && j < s->m &&
        !isDigit(s->a[i]) &&
        !isDigit(s->b[j]) &&
        s->a[i] == s->b[j]) {
        if (dfs(s, i + 1, j + 1, 0))
            return true;
    }

    return false;
}

bool possiblyEquals(char* s1, char* s2) {
    State s = {s1, s2, (int)strlen(s1),
                        (int)strlen(s2), NULL};

    size_t count =
        (size_t)(s.n + 1) * (s.m + 1) * WIDTH;

    s.seen = calloc(count, sizeof(unsigned char));

    if (!s.seen)
        return false;

    bool result = dfs(&s, 0, 0, 0);

    free(s.seen);

    return result;
}
