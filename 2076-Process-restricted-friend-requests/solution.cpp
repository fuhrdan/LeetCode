#include <numeric>
#include <utility>
#include <vector>
using namespace std;

class Solution {
    vector<int> parent, sizes;

    int findRoot(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        sizes.assign(n, 1);

        vector<bool> result;
        result.reserve(requests.size());
        for (const auto& request : requests) {
            int rootU = findRoot(request[0]);
            int rootV = findRoot(request[1]);
            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool allowed = true;
            for (const auto& restriction : restrictions) {
                int rootX = findRoot(restriction[0]);
                int rootY = findRoot(restriction[1]);
                if ((rootX == rootU && rootY == rootV) ||
                    (rootX == rootV && rootY == rootU)) {
                    allowed = false;
                    break;
                }
            }

            result.push_back(allowed);
            if (allowed) {
                if (sizes[rootU] < sizes[rootV]) swap(rootU, rootV);
                parent[rootV] = rootU;
                sizes[rootU] += sizes[rootV];
            }
        }
        return result;
    }
};
