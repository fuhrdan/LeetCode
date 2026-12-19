#include <string>
#include <vector>

class Solution {
public:
    bool isPrefixString(std::string s, std::vector<std::string>& words) {
        std::size_t pos = 0;

        for (const std::string& word : words) {
            for (char ch : word) {
                if (pos == s.size() || s[pos] != ch) {
                    return false;
                }

                ++pos;
            }

            if (pos == s.size()) {
                return true;
            }
        }

        return false;
    }
};
