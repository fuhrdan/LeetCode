impl Solution {
    pub fn appeal_sum(s: String) -> i64 {
        let mut last = [0i64; 26];
        let mut ending = 0i64;
        let mut total = 0i64;

        for (i, ch) in s.bytes().enumerate() {
            let c = (ch - b'a') as usize;
            let position = i as i64 + 1;

            ending += position - last[c];
            total += ending;

            last[c] = position;
        }

        total
    }
}
