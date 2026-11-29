#include <stdbool.h>
#include <stdlib.h>

static int find_root(int *parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];  // Path compression by halving.
        x = parent[x];
    }
    return x;
}

// LeetCode C signature. Caller owns the returned array.
bool *friendRequests(int n, int **restrictions, int restrictionsSize,
                     int *restrictionsColSize, int **requests,
                     int requestsSize, int *requestsColSize, int *returnSize) {
    (void)restrictionsColSize;
    (void)requestsColSize;
    *returnSize = 0;

    int *parent = malloc((size_t)n * sizeof(*parent));
    int *size = malloc((size_t)n * sizeof(*size));
    bool *answer = malloc((size_t)requestsSize * sizeof(*answer));
    if (!parent || !size || !answer) {
        free(parent);
        free(size);
        free(answer);
        return NULL;
    }

    for (int i = 0; i < n; ++i) {
        parent[i] = i;
        size[i] = 1;
    }

    for (int i = 0; i < requestsSize; ++i) {
        int rootU = find_root(parent, requests[i][0]);
        int rootV = find_root(parent, requests[i][1]);

        if (rootU == rootV) {
            answer[i] = true;  // Already connected; nothing changes.
            continue;
        }

        bool allowed = true;
        for (int j = 0; j < restrictionsSize; ++j) {
            int rootX = find_root(parent, restrictions[j][0]);
            int rootY = find_root(parent, restrictions[j][1]);
            if ((rootX == rootU && rootY == rootV) ||
                (rootX == rootV && rootY == rootU)) {
                allowed = false;
                break;
            }
        }

        answer[i] = allowed;
        if (allowed) {
            // Only commit the merge after checking all restrictions.
            if (size[rootU] < size[rootV]) {
                int temp = rootU;
                rootU = rootV;
                rootV = temp;
            }
            parent[rootV] = rootU;
            size[rootU] += size[rootV];
        }
    }

    free(parent);
    free(size);
    *returnSize = requestsSize;
    return answer;
}
