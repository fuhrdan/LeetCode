impl Solution {
    pub fn remove_kdigits(num: String, k: i32) -> String {
        let mut remaining = k as usize;
        let mut stack: Vec<u8> = Vec::with_capacity(num.len());

        for digit in num.bytes() {
            while remaining > 0 && stack.last().is_some_and(|&last| last > digit) {
                stack.pop();
                remaining -= 1;
            }
            stack.push(digit);
        }

        // Delete any remaining digits from the end.
        stack.truncate(stack.len() - remaining);

        let start = stack.iter().position(|&digit| digit != b'0');
        match start {
            Some(index) => String::from_utf8(stack[index..].to_vec()).unwrap(),
            None => "0".to_string(),
        }
    }
}
