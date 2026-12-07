class Solution {
    public int minimumBuckets(String hamsters) {
        char[] street = hamsters.toCharArray();
        int buckets = 0;

        for (int i = 0; i < street.length; i++) {
            if (street[i] != 'H') continue;
            if (i > 0 && street[i - 1] == 'B') continue;

            if (i + 1 < street.length && street[i + 1] == '.') {
                street[i + 1] = 'B'; // Prefer right; it may feed another hamster.
            } else if (i > 0 && street[i - 1] == '.') {
                street[i - 1] = 'B';
            } else {
                return -1;
            }
            buckets++;
        }
        return buckets;
    }
}
