#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool allowed[128][128] = {};
        for (const auto& mapping : mappings) {
            unsigned char from = static_cast<unsigned char>(mapping[0]);
            unsigned char to = static_cast<unsigned char>(mapping[1]);
            allowed[from][to] = true;
        }

        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());
        for (int start = 0; start <= n - m; ++start) {
            int j = 0;
            for (; j < m; ++j) {
                unsigned char from = static_cast<unsigned char>(sub[j]);
                unsigned char to = static_cast<unsigned char>(s[start + j]);
                if (from != to && !allowed[from][to]) {
                    break;
                }
            }
            if (j == m) {
                return true;
            }
        }
        return false;
    }
};
