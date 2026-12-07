#include <string.h>

int minimumBuckets(char *hamsters) {
    int n = (int)strlen(hamsters);
    int buckets = 0;

    for (int i = 0; i < n; i++) {
        if (hamsters[i] != 'H') {
            continue;
        }
        if (i > 0 && hamsters[i - 1] == 'B') {
            continue;  /* Already fed by a bucket to the left. */
        }
        if (i + 1 < n && hamsters[i + 1] == '.') {
            hamsters[i + 1] = 'B';  /* Prefer right: can feed the next hamster. */
        } else if (i > 0 && hamsters[i - 1] == '.') {
            hamsters[i - 1] = 'B';
        } else {
            return -1;
        }
        buckets++;
    }
    return buckets;
}
