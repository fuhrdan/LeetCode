class Solution {
    public int minDeletion(String s, int k) {
        int[] freq = new int[26];
        int[] buckets = new int[17];
        int distinct = 0;
        int deletions = 0;

        for (int i = 0; i < s.length(); i++) {
            if (freq[s.charAt(i) - 'a']++ == 0) {
                distinct++;
            }
        }

        for (int f : freq) {
            if (f > 0) {
                buckets[f]++;
            }
        }

        for (int f = 1; f <= 16 && distinct > k; f++) {
            int remove = Math.min(distinct - k, buckets[f]);
            deletions += remove * f;
            distinct -= remove;
        }

        return deletions;
    }
}
