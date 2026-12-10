#include <string>
using namespace std;

class Solution {
public:
    string removeKdigits(string num, int k) {
        string stack;
        stack.reserve(num.size());

        for (char digit : num) {
            while (k > 0 && !stack.empty() && stack.back() > digit) {
                stack.pop_back();
                --k;
            }
            stack.push_back(digit);
        }

        // Delete remaining digits from the end.
        stack.resize(stack.size() - static_cast<size_t>(k));

        size_t start = stack.find_first_not_of('0');
        return start == string::npos ? "0" : stack.substr(start);
    }
};
