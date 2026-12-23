#include <string>

class Solution {
public:
    long long appealSum(std::string s) {
        int last[26] = {};
        long long ending = 0;
        long long total = 0;
        int n = static_cast<int>(s.size());

        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            int position = i + 1;

            ending += position - last[c];
            total += ending;

            last[c] = position;
        }

        return total;
    }
};
