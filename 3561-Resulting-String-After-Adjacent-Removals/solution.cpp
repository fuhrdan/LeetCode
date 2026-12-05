#include <string>
#include <cstdlib>
using namespace std;

class Solution {
public:
    string resultingString(string s) {
        string stack;
        stack.reserve(s.size());

        for (char current : s) {
            if (!stack.empty()) {
                int distance = abs((int)stack.back() - (int)current);
                if (distance == 1 || distance == 25) {
                    stack.pop_back();
                    continue;
                }
            }
            stack.push_back(current);
        }

        return stack;
    }
};
