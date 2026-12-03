#include <vector>
#include <queue>
using namespace std;

class Solution {
    static vector<int> topologicalOrder(const vector<vector<int>>& graph,
                                        vector<int> indegree) {
        queue<int> ready;
        for (int i = 0; i < (int)graph.size(); ++i) {
            if (indegree[i] == 0) ready.push(i);
        }
        vector<int> order;
        order.reserve(graph.size());
        while (!ready.empty()) {
            int u = ready.front();
            ready.pop();
            order.push_back(u);
            for (int v : graph[u]) {
                if (--indegree[v] == 0) ready.push(v);
            }
        }
        if (order.size() != graph.size()) return {};
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        // Every ungrouped item is treated as its own one-item group.
        vector<int> owner = group;
        int groupCount = m;
        for (int i = 0; i < n; ++i) {
            if (owner[i] == -1) owner[i] = groupCount++;
        }

        vector<vector<int>> itemGraph(n), groupGraph(groupCount);
        vector<int> itemIndegree(n, 0), groupIndegree(groupCount, 0);
        for (int v = 0; v < n; ++v) {
            for (int u : beforeItems[v]) {
                itemGraph[u].push_back(v);
                ++itemIndegree[v];
                if (owner[u] != owner[v]) {
                    groupGraph[owner[u]].push_back(owner[v]);
                    ++groupIndegree[owner[v]];
                }
            }
        }

        vector<int> groups = topologicalOrder(groupGraph, groupIndegree);
        if (groups.size() != (size_t)groupCount) return {};
        vector<int> items = topologicalOrder(itemGraph, itemIndegree);
        if (items.size() != (size_t)n) return {};

        // Item topological order remains valid when grouped according to
        // the group topological order, because cross-group edges point forward.
        vector<vector<int>> bucket(groupCount);
        for (int item : items) bucket[owner[item]].push_back(item);

        vector<int> answer;
        answer.reserve(n);
        for (int g : groups) {
            answer.insert(answer.end(), bucket[g].begin(), bucket[g].end());
        }
        return answer;
    }
};
