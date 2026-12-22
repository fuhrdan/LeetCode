int minDeletion(char* s, int k) {
    int freq[26] = {0};
    int buckets[17] = {0};
    int distinct = 0;
    int deletions = 0;

    // Count character frequencies.
    for (int i = 0; s[i] != '\0'; i++) {
        if (freq[s[i] - 'a']++ == 0) {
            distinct++;
        }
    }

    // Count how many characters have each frequency.
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            buckets[freq[i]]++;
        }
    }

    // Remove the least frequent characters first.
    for (int f = 1; f <= 16 && distinct > k; f++) {
        int remove = distinct - k;

        if (remove > buckets[f]) {
            remove = buckets[f];
        }

        deletions += remove * f;
        distinct -= remove;
    }

    return deletions;
}
