class Solution {
    private static final int OFFSET = 999;
    private static final int WIDTH = 1999;

    private boolean isDigit(char c) {
        return c >= '1' && c <= '9';
    }

    private boolean dfs(String a, String b, int i, int j,
                        int diff, boolean[] seen) {
        int n = a.length(), m = b.length();

        if (i == n && j == m)
            return diff == 0;

        int index = (i * (m + 1) + j) * WIDTH + diff + OFFSET;

        if (seen[index])
            return false;
        seen[index] = true;

        if (diff <= 0) {
            int value = 0;
            for (int p = i; p < n && isDigit(a.charAt(p)); p++) {
                value = value * 10 + a.charAt(p) - '0';
                if (dfs(a, b, p + 1, j, diff + value, seen))
                    return true;
            }
        }

        if (diff >= 0) {
            int value = 0;
            for (int p = j; p < m && isDigit(b.charAt(p)); p++) {
                value = value * 10 + b.charAt(p) - '0';
                if (dfs(a, b, i, p + 1, diff - value, seen))
                    return true;
            }
        }

        if (diff < 0 && i < n && !isDigit(a.charAt(i)))
            if (dfs(a, b, i + 1, j, diff + 1, seen))
                return true;

        if (diff > 0 && j < m && !isDigit(b.charAt(j)))
            if (dfs(a, b, i, j + 1, diff - 1, seen))
                return true;

        if (diff == 0 && i < n && j < m &&
            !isDigit(a.charAt(i)) && !isDigit(b.charAt(j)) &&
            a.charAt(i) == b.charAt(j))
            return dfs(a, b, i + 1, j + 1, 0, seen);

        return false;
    }

    public boolean possiblyEquals(String s1, String s2) {
        boolean[] seen =
            new boolean[(s1.length() + 1) * (s2.length() + 1) * WIDTH];
        return dfs(s1, s2, 0, 0, 0, seen);
    }
}
