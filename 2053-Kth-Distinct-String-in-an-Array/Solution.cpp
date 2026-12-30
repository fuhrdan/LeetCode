#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> freq;
        freq.reserve(arr.size());

        for (const string& word : arr)
            ++freq[word];

        for (const string& word : arr) {
            if (freq.at(word) == 1 && --k == 0)
                return word;
        }

        return "";
    }
};
