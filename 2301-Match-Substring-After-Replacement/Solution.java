class Solution {
    public boolean matchReplacement(String s, String sub, char[][] mappings) {
        boolean[][] allowed = new boolean[128][128];
        for (char[] mapping : mappings) {
            allowed[mapping[0]][mapping[1]] = true;
        }

        int n = s.length();
        int m = sub.length();
        for (int start = 0; start <= n - m; start++) {
            int j = 0;
            while (j < m) {
                char from = sub.charAt(j);
                char to = s.charAt(start + j);
                if (from != to && !allowed[from][to]) {
                    break;
                }
                j++;
            }
            if (j == m) {
                return true;
            }
        }
        return false;
    }
}
