#include <string>
using namespace std;

class Solution {
public:
    bool checkString(string s) {
        bool seenB = false;
        for (char c : s) {
            if (c == 'b') {
                seenB = true;
            } else if (seenB) {  // 'a' after 'b' violates the condition.
                return false;
            }
        }
        return true;
    }
};
