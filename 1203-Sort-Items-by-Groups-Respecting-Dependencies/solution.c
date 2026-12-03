#include <stdlib.h>
#include <string.h>

// Kahn's topological sort using arrays of linked adjacency lists.
// Returns 1 on success, 0 if the graph has a directed cycle.
static int topo(int count, const int* head, const int* to,
                const int* next, int* indegree, int* queue, int* order) {
    int front = 0, back = 0, used = 0;
    for (int i = 0; i < count; ++i) {
        if (indegree[i] == 0) queue[back++] = i;
    }
    while (front < back) {
        int u = queue[front++];
        order[used++] = u;
        for (int edge = head[u]; edge != -1; edge = next[edge]) {
            int v = to[edge];
            if (--indegree[v] == 0) queue[back++] = v;
        }
    }
    return used == count;
}

int* sortItems(int n, int m, int* group, int groupSize,
               int** beforeItems, int beforeItemsSize,
               int* beforeItemsColSize, int* returnSize) {
    (void)groupSize;
    (void)beforeItemsSize;
    *returnSize = 0;

    int groupCount = m;
    int* owner = malloc((size_t)n * sizeof(int));
    if (!owner) return NULL;
    for (int i = 0; i < n; ++i) {
        owner[i] = group[i] == -1 ? groupCount++ : group[i];
    }

    size_t edgeCount = 0;
    for (int i = 0; i < n; ++i) edgeCount += (size_t)beforeItemsColSize[i];
    size_t allocEdges = edgeCount ? edgeCount : 1;
    int* itemHead = malloc((size_t)n * sizeof(int));
    int* groupHead = malloc((size_t)groupCount * sizeof(int));
    int* itemTo = malloc(allocEdges * sizeof(int));
    int* itemNext = malloc(allocEdges * sizeof(int));
    int* groupTo = malloc(allocEdges * sizeof(int));
    int* groupNext = malloc(allocEdges * sizeof(int));
    int* itemDegree = calloc((size_t)n, sizeof(int));
    int* groupDegree = calloc((size_t)groupCount, sizeof(int));
    int* queue = malloc((size_t)(groupCount > n ? groupCount : n) * sizeof(int));
    int* itemOrder = malloc((size_t)n * sizeof(int));
    int* groupOrder = malloc((size_t)groupCount * sizeof(int));
    int* offsets = calloc((size_t)groupCount + 1, sizeof(int));
    int* positions = malloc((size_t)groupCount * sizeof(int));
    int* grouped = malloc((size_t)n * sizeof(int));
    int* answer = malloc((size_t)n * sizeof(int));

    if (!itemHead || !groupHead || !itemTo || !itemNext ||
        !groupTo || !groupNext || !itemDegree || !groupDegree ||
        !queue || !itemOrder || !groupOrder || !offsets ||
        !positions || !grouped || !answer) goto cleanup;

    for (int i = 0; i < n; ++i) itemHead[i] = -1;
    for (int g = 0; g < groupCount; ++g) groupHead[g] = -1;
    int ie = 0, ge = 0;
    for (int v = 0; v < n; ++v) {
        for (int j = 0; j < beforeItemsColSize[v]; ++j) {
            int u = beforeItems[v][j];
            itemTo[ie] = v;
            itemNext[ie] = itemHead[u];
            itemHead[u] = ie++;
            ++itemDegree[v];
            if (owner[u] != owner[v]) {
                int src = owner[u], dst = owner[v];
                groupTo[ge] = dst;
                groupNext[ge] = groupHead[src];
                groupHead[src] = ge++;
                ++groupDegree[dst];
            }
        }
    }

    if (!topo(groupCount, groupHead, groupTo, groupNext,
              groupDegree, queue, groupOrder)) goto cleanup;
    if (!topo(n, itemHead, itemTo, itemNext,
              itemDegree, queue, itemOrder)) goto cleanup;

    for (int i = 0; i < n; ++i) ++offsets[owner[i] + 1];
    for (int g = 0; g < groupCount; ++g) offsets[g + 1] += offsets[g];
    memcpy(positions, offsets, (size_t)groupCount * sizeof(int));
    for (int i = 0; i < n; ++i) {
        int item = itemOrder[i];
        grouped[positions[owner[item]]++] = item;
    }
    int at = 0;
    for (int i = 0; i < groupCount; ++i) {
        int g = groupOrder[i];
        for (int j = offsets[g]; j < offsets[g + 1]; ++j) {
            answer[at++] = grouped[j];
        }
    }
    *returnSize = n;

cleanup:
    free(owner);
    free(itemHead);
    free(groupHead);
    free(itemTo);
    free(itemNext);
    free(groupTo);
    free(groupNext);
    free(itemDegree);
    free(groupDegree);
    free(queue);
    free(itemOrder);
    free(groupOrder);
    free(offsets);
    free(positions);
    free(grouped);
    if (*returnSize != n) {
        free(answer);
        return NULL;
    }
    return answer;
}
