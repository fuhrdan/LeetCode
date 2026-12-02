
class Solution {
    private int[] parent;
    private int[] componentSize;

    private int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (componentSize[a] < componentSize[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        parent[b] = a;
        componentSize[a] += componentSize[b];
    }

    public String smallestStringWithSwaps(String s, java.util.List<java.util.List<Integer>> pairs) {
        int n = s.length();
        parent = new int[n];
        componentSize = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            componentSize[i] = 1;
        }
        for (java.util.List<Integer> pair : pairs)
            unite(pair.get(0), pair.get(1));

        // Flat array avoids allocating n separate 26-element arrays.
        int[] count = new int[n * 26];
        for (int i = 0; i < n; i++)
            count[find(i) * 26 + (s.charAt(i) - 'a')]++;

        char[] answer = new char[n];
        for (int i = 0; i < n; i++) {
            int offset = find(i) * 26;
            for (int letter = 0; letter < 26; letter++) {
                if (count[offset + letter] > 0) {
                    answer[i] = (char) ('a' + letter);
                    count[offset + letter]--;
                    break;
                }
            }
        }
        return new String(answer);
    }
}
