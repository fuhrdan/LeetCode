#include <string>
using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        const int n = static_cast<int>(hamsters.size());
        int buckets = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') continue;
            if (i > 0 && hamsters[i - 1] == 'B') continue;

            if (i + 1 < n && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';  // Prefer right to help future hamsters.
            } else if (i > 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
            } else {
                return -1;
            }
            buckets++;
        }
        return buckets;
    }
};
