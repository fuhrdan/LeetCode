impl Solution {
    pub fn min_deletion(s: String, k: i32) -> i32 {
        let mut freq = [0usize; 26];
        let mut buckets = [0usize; 17];
        let mut distinct = 0usize;
        let mut deletions = 0usize;
        let k = k as usize;

        for ch in s.bytes() {
            let idx = (ch - b'a') as usize;

            if freq[idx] == 0 {
                distinct += 1;
            }

            freq[idx] += 1;
        }

        for &f in &freq {
            if f > 0 {
                buckets[f] += 1;
            }
        }

        for f in 1..=16 {
            if distinct <= k {
                break;
            }

            let remove = (distinct - k).min(buckets[f]);
            deletions += remove * f;
            distinct -= remove;
        }

        deletions as i32
    }
}
