#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = static_cast<int>(land.size());
        int n = static_cast<int>(land[0].size());
        vector<vector<int>> result;

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (land[r][c] != 1) continue;

                int r2 = r, c2 = c;
                while (c2 + 1 < n && land[r][c2 + 1] == 1) ++c2;
                while (r2 + 1 < m && land[r2 + 1][c] == 1) ++r2;

                for (int i = r; i <= r2; ++i)
                    for (int j = c; j <= c2; ++j)
                        land[i][j] = 0;

                result.push_back({r, c, r2, c2});
            }
        }
        return result;
    }
};
