#include <string>
#include <vector>

class Solution {
    static constexpr int OFFSET = 999;
    static constexpr int WIDTH = 1999;

    static bool isDigit(char c) {
        return c >= '1' && c <= '9';
    }

    static bool dfs(const std::string& a, const std::string& b,
                    int i, int j, int diff,
                    std::vector<unsigned char>& seen) {
        int n = static_cast<int>(a.size());
        int m = static_cast<int>(b.size());

        if (i == n && j == m)
            return diff == 0;

        std::size_t index =
            (static_cast<std::size_t>(i) * (m + 1) + j) * WIDTH
            + (diff + OFFSET);

        if (seen[index])
            return false;
        seen[index] = 1;

        if (diff <= 0) {
            int value = 0;
            for (int p = i; p < n && isDigit(a[p]); ++p) {
                value = value * 10 + a[p] - '0';
                if (dfs(a, b, p + 1, j, diff + value, seen))
                    return true;
            }
        }

        if (diff >= 0) {
            int value = 0;
            for (int p = j; p < m && isDigit(b[p]); ++p) {
                value = value * 10 + b[p] - '0';
                if (dfs(a, b, i, p + 1, diff - value, seen))
                    return true;
            }
        }

        if (diff < 0 && i < n && !isDigit(a[i]))
            if (dfs(a, b, i + 1, j, diff + 1, seen))
                return true;

        if (diff > 0 && j < m && !isDigit(b[j]))
            if (dfs(a, b, i, j + 1, diff - 1, seen))
                return true;

        if (diff == 0 && i < n && j < m &&
            !isDigit(a[i]) && !isDigit(b[j]) && a[i] == b[j])
            return dfs(a, b, i + 1, j + 1, 0, seen);

        return false;
    }

public:
    bool possiblyEquals(std::string s1, std::string s2) {
        std::vector<unsigned char> seen(
            (s1.size() + 1) * (s2.size() + 1) * WIDTH, 0);
        return dfs(s1, s2, 0, 0, 0, seen);
    }
};
