impl Solution {
    pub fn resulting_string(s: String) -> String {
        // The problem guarantees lowercase ASCII characters.
        let mut stack: Vec<u8> = Vec::with_capacity(s.len());

        for current in s.bytes() {
            if let Some(&previous) = stack.last() {
                let distance = previous.abs_diff(current);
                if distance == 1 || distance == 25 {
                    stack.pop();
                    continue;
                }
            }
            stack.push(current);
        }

        String::from_utf8(stack).expect("input contains only lowercase ASCII")
    }
}
