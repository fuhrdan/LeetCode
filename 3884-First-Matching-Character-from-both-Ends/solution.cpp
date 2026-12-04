#include <string>
using namespace std;

class Solution {
public:
    int firstMatchingIndex(string s) {
        const int n = static_cast<int>(s.size());
        for (int i = 0; i < (n + 1) / 2; i++) {
            if (s[i] == s[n - i - 1]) {
                return i;
            }
        }
        return -1;
    }
};
