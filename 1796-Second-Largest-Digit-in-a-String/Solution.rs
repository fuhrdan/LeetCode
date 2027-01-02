impl Solution {
    pub fn second_highest(s: String) -> i32 {
        let mut largest = -1;
        let mut second_largest = -1;

        for c in s.bytes() {
            if !c.is_ascii_digit() {
                continue;
            }

            let digit = (c - b'0') as i32;
            if digit > largest {
                second_largest = largest;
                largest = digit;
            } else if digit < largest && digit > second_largest {
                second_largest = digit;
            }
        }

        second_largest
    }
}
