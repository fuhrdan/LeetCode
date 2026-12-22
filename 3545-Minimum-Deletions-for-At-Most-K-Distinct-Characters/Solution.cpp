#include <algorithm>
#include <string>

class Solution {
public:
    int minDeletion(std::string s, int k) {
        int freq[26] = {};
        int buckets[17] = {};
        int distinct = 0;
        int deletions = 0;

        for (char ch : s) {
            if (freq[ch - 'a']++ == 0) {
                ++distinct;
            }
        }

        for (int f : freq) {
            if (f > 0) {
                ++buckets[f];
            }
        }

        for (int f = 1; f <= 16 && distinct > k; ++f) {
            int remove = std::min(distinct - k, buckets[f]);
            deletions += remove * f;
            distinct -= remove;
        }

        return deletions;
    }
};
