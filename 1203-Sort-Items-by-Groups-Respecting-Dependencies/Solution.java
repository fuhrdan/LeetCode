import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

class Solution {
    // Kahn's algorithm over an adjacency list stored in primitive arrays.
    // Returning null means the graph contains a directed cycle.
    private static int[] topo(int count, int[] head, int[] to,
                              int[] next, int[] indegree) {
        int[] queue = new int[count];
        int[] order = new int[count];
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
        return used == count ? order : null;
    }

    public int[] sortItems(int n, int m, int[] group,
                           List<List<Integer>> beforeItems) {
        int[] owner = group.clone();
        int groupCount = m;
        for (int i = 0; i < n; ++i) {
            if (owner[i] == -1) owner[i] = groupCount++;
        }

        int edges = 0;
        for (List<Integer> predecessors : beforeItems) {
            edges += predecessors.size();
        }
        int[] itemHead = new int[n], groupHead = new int[groupCount];
        Arrays.fill(itemHead, -1);
        Arrays.fill(groupHead, -1);
        int[] itemTo = new int[edges], itemNext = new int[edges];
        int[] groupTo = new int[edges], groupNext = new int[edges];
        int[] itemDegree = new int[n], groupDegree = new int[groupCount];

        int itemEdge = 0, groupEdge = 0;
        for (int v = 0; v < n; ++v) {
            for (int u : beforeItems.get(v)) {
                itemTo[itemEdge] = v;
                itemNext[itemEdge] = itemHead[u];
                itemHead[u] = itemEdge++;
                ++itemDegree[v];

                if (owner[u] != owner[v]) {
                    int source = owner[u];
                    int target = owner[v];
                    groupTo[groupEdge] = target;
                    groupNext[groupEdge] = groupHead[source];
                    groupHead[source] = groupEdge++;
                    ++groupDegree[target];
                }
            }
        }

        int[] groupOrder = topo(groupCount, groupHead, groupTo,
                                groupNext, groupDegree);
        if (groupOrder == null) return new int[0];
        int[] itemOrder = topo(n, itemHead, itemTo, itemNext, itemDegree);
        if (itemOrder == null) return new int[0];

        // Counting-sort the item order by group (preserving within-group order).
        int[] offsets = new int[groupCount + 1];
        for (int item : itemOrder) ++offsets[owner[item] + 1];
        for (int g = 0; g < groupCount; ++g) offsets[g + 1] += offsets[g];
        int[] position = offsets.clone();
        int[] grouped = new int[n];
        for (int item : itemOrder) grouped[position[owner[item]]++] = item;

        int[] answer = new int[n];
        int at = 0;
        for (int g : groupOrder) {
            for (int j = offsets[g]; j < offsets[g + 1]; ++j) {
                answer[at++] = grouped[j];
            }
        }
        return answer;
    }
}
