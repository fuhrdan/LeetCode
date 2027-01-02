#include <string>
using namespace std;

class Solution {
public:
    int secondHighest(string s) {
        int largest = -1;
        int secondLargest = -1;

        for (char c : s) {
            if (c < '0' || c > '9')
                continue;

            int digit = c - '0';
            if (digit > largest) {
                secondLargest = largest;
                largest = digit;
            } else if (digit < largest && digit > secondLargest) {
                secondLargest = digit;
            }
        }

        return secondLargest;
    }
};
