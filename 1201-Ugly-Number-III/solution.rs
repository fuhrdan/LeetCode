impl Solution {
    fn gcd(mut a: i64, mut b: i64) -> i64 {
        while b != 0 {
            let remainder = a % b;
            a = b;
            b = remainder;
        }
        a
    }

    fn lcm(a: i64, b: i64) -> i64 {
        a / Self::gcd(a, b) * b
    }

    pub fn nth_ugly_number(n: i32, a: i32, b: i32, c: i32) -> i32 {
        let (a, b, c) = (a as i64, b as i64, c as i64);
        let ab = Self::lcm(a, b);
        let ac = Self::lcm(a, c);
        let bc = Self::lcm(b, c);
        let abc = Self::lcm(ab, c);

        let (mut low, mut high) = (1_i64, 2_000_000_000_i64);
        while low < high {
            let mid = low + (high - low) / 2;
            let count = mid / a + mid / b + mid / c
                      - mid / ab - mid / ac - mid / bc
                      + mid / abc;
            if count >= n as i64 {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        low as i32
    }
}
