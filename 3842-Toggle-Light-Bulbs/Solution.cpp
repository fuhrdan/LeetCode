#include <vector>
using namespace std;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bool on[101] = {};

        for (int b : bulbs) {
            on[b] = !on[b];
        }

        vector<int> result;
        for (int b = 1; b <= 100; ++b) {
            if (on[b]) {
                result.push_back(b);
            }
        }

        return result;
    }
};
