class Solution {
    public long appealSum(String s) {
        int[] last = new int[26];
        long ending = 0;
        long total = 0;

        for (int i = 0; i < s.length(); i++) {
            int c = s.charAt(i) - 'a';
            int position = i + 1;

            ending += position - last[c];
            total += ending;

            last[c] = position;
        }

        return total;
    }
}
