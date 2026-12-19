impl Solution {
    pub fn is_prefix_string(s: String, words: Vec<String>) -> bool {
        let target = s.as_bytes();
        let mut pos = 0usize;

        for word in &words {
            for &ch in word.as_bytes() {
                if pos == target.len() || target[pos] != ch {
                    return false;
                }

                pos += 1;
            }

            if pos == target.len() {
                return true;
            }
        }

        false
    }
}
