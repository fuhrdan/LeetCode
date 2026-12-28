#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> ends(n, 0);

        for (int i = 0; i < n; ++i) {
            if (lights[i] == 0)
                continue;

            int left = max(0, i - lights[i]);
            int right = min(n, i + lights[i] + 1);
            ends[left] = max(ends[left], right);
        }

        int answer = 0;
        int reach = 0;
        for (int i = 0; i < n; ++i) {
            reach = max(reach, ends[i]);
            if (i >= reach) {
                ++answer;
                reach = min(n, i + 3);
            }
        }

        return answer;
    }
};
