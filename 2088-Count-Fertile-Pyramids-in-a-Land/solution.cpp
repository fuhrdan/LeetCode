#include <algorithm>
#include <vector>
using namespace std;

class Solution {
    static int countDirection(const vector<vector<int>>& grid, bool fromTop) {
        const int rows = static_cast<int>(grid.size());
        const int cols = static_cast<int>(grid[0].size());
        vector<int> previous(cols, 0), current(cols, 0);
        int total = 0;

        for (int step = 0; step < rows; ++step) {
            const int r = fromTop ? step : rows - 1 - step;
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 0) {
                    current[c] = 0;
                    continue;
                }
                int height = 1;
                if (c > 0 && c + 1 < cols) {
                    height += min({previous[c - 1], previous[c], previous[c + 1]});
                }
                current[c] = height;
                total += height - 1;
            }
            previous.swap(current);
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        return countDirection(grid, false) + countDirection(grid, true);
    }
};
