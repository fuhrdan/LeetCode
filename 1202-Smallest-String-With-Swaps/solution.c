#include <stdlib.h>
#include <string.h>

static int find_root(int *parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

static void unite(int *parent, int *size, int a, int b) {
    a = find_root(parent, a);
    b = find_root(parent, b);
    if (a == b) return;
    if (size[a] < size[b]) {
        int tmp = a;
        a = b;
        b = tmp;
    }
    parent[b] = a;
    size[a] += size[b];
}

/* LeetCode entry point. Caller owns the returned, heap-allocated string. */
char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize,
                              int* pairsColSize) {
    (void)pairsColSize;
    int n = (int)strlen(s);
    int *parent = (int*)malloc((size_t)n * sizeof(int));
    int *size = (int*)malloc((size_t)n * sizeof(int));
    int *count = (int*)calloc((size_t)n * 26, sizeof(int));
    char *answer = (char*)malloc((size_t)n + 1);
    if (!parent || !size || !count || !answer) {
        free(parent);
        free(size);
        free(count);
        free(answer);
        return NULL;
    }

    for (int i = 0; i < n; ++i) {
        parent[i] = i;
        size[i] = 1;
    }
    for (int i = 0; i < pairsSize; ++i)
        unite(parent, size, pairs[i][0], pairs[i][1]);

    /* Indices in the same component can permute their characters freely. */
    for (int i = 0; i < n; ++i) {
        int root = find_root(parent, i);
        ++count[(size_t)root * 26 + (s[i] - 'a')];
    }

    /* Visit indices in ascending order; use the smallest remaining letter. */
    for (int i = 0; i < n; ++i) {
        int root = find_root(parent, i);
        size_t offset = (size_t)root * 26;
        for (int letter = 0; letter < 26; ++letter) {
            if (count[offset + letter] != 0) {
                answer[i] = (char)('a' + letter);
                --count[offset + letter];
                break;
            }
        }
    }
    answer[n] = '\0';
    free(parent);
    free(size);
    free(count);
    return answer;
}
