impl Solution {
    pub fn replace_digits(s: String) -> String {
        let mut bytes = s.into_bytes();
        for i in (1..bytes.len()).step_by(2) {
            bytes[i] = bytes[i - 1] + (bytes[i] - b'0');
        }
        // Inputs are lowercase ASCII letters and ASCII digits; outputs
        // are guaranteed to remain lowercase ASCII letters.
        String::from_utf8(bytes).expect("valid lowercase ASCII result")
    }
}
