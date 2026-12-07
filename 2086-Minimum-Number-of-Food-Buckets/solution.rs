impl Solution {
    pub fn minimum_buckets(hamsters: String) -> i32 {
        let mut street = hamsters.into_bytes();
        let mut buckets = 0;

        for i in 0..street.len() {
            if street[i] != b'H' {
                continue;
            }
            if i > 0 && street[i - 1] == b'B' {
                continue;
            }

            if i + 1 < street.len() && street[i + 1] == b'.' {
                street[i + 1] = b'B'; // Prefer right to help another hamster.
            } else if i > 0 && street[i - 1] == b'.' {
                street[i - 1] = b'B';
            } else {
                return -1;
            }
            buckets += 1;
        }
        buckets
    }
}
