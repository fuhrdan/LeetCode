#include <algorithm>
#include <array>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

class Solution {
    vector<int> parent, componentSize;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (componentSize[a] < componentSize[b]) swap(a, b);
        parent[b] = a;
        componentSize[a] += componentSize[b];
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        componentSize.assign(n, 1);
        for (const auto& pair : pairs) unite(pair[0], pair[1]);

        vector<array<int, 26>> count(n);
        for (int i = 0; i < n; ++i)
            ++count[find(i)][s[i] - 'a'];

        string answer(n, ' ');
        for (int i = 0; i < n; ++i) {
            auto& letters = count[find(i)];
            for (int letter = 0; letter < 26; ++letter) {
                if (letters[letter] > 0) {
                    answer[i] = static_cast<char>('a' + letter);
                    --letters[letter];
                    break;
                }
            }
        }
        return answer;
    }
};
