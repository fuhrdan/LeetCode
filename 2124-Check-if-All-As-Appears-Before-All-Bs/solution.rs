impl Solution {
    pub fn check_string(s: String) -> bool {
        let mut seen_b = false;

        for c in s.bytes() {
            if c == b'b' {
                seen_b = true;
            } else if seen_b { // 'a' after 'b' violates the condition.
                return false;
            }
        }
        true
    }
}
