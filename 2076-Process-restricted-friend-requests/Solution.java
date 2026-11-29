class Solution {
    private int findRoot(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    public boolean[] friendRequests(int n, int[][] restrictions, int[][] requests) {
        int[] parent = new int[n];
        int[] sizes = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            sizes[i] = 1;
        }

        boolean[] result = new boolean[requests.length];
        for (int i = 0; i < requests.length; ++i) {
            int rootU = findRoot(parent, requests[i][0]);
            int rootV = findRoot(parent, requests[i][1]);
            if (rootU == rootV) {
                result[i] = true;
                continue;
            }

            boolean allowed = true;
            for (int[] restriction : restrictions) {
                int rootX = findRoot(parent, restriction[0]);
                int rootY = findRoot(parent, restriction[1]);
                if ((rootX == rootU && rootY == rootV) ||
                    (rootX == rootV && rootY == rootU)) {
                    allowed = false;
                    break;
                }
            }

            result[i] = allowed;
            if (allowed) {
                if (sizes[rootU] < sizes[rootV]) {
                    int temp = rootU;
                    rootU = rootV;
                    rootV = temp;
                }
                parent[rootV] = rootU;
                sizes[rootU] += sizes[rootV];
            }
        }
        return result;
    }
}
