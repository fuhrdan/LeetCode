impl Solution {
    const OFFSET: i32 = 999;
    const WIDTH: usize = 1999;

    fn dfs(a: &[u8], b: &[u8], i: usize, j: usize,
           diff: i32, seen: &mut [bool]) -> bool {
        let n = a.len();
        let m = b.len();

        if i == n && j == m {
            return diff == 0;
        }

        let index = (i * (m + 1) + j) * Self::WIDTH
            + (diff + Self::OFFSET) as usize;

        if seen[index] {
            return false;
        }
        seen[index] = true;

        if diff <= 0 {
            let mut value = 0i32;
            let mut p = i;

            while p < n && a[p].is_ascii_digit() {
                value = value * 10 + i32::from(a[p] - b'0');

                if Self::dfs(a, b, p + 1, j, diff + value, seen) {
                    return true;
                }

                p += 1;
            }
        }

        if diff >= 0 {
            let mut value = 0i32;
            let mut p = j;

            while p < m && b[p].is_ascii_digit() {
                value = value * 10 + i32::from(b[p] - b'0');

                if Self::dfs(a, b, i, p + 1, diff - value, seen) {
                    return true;
                }

                p += 1;
            }
        }

        if diff < 0 && i < n && !a[i].is_ascii_digit()
            && Self::dfs(a, b, i + 1, j, diff + 1, seen) {
            return true;
        }

        if diff > 0 && j < m && !b[j].is_ascii_digit()
            && Self::dfs(a, b, i, j + 1, diff - 1, seen) {
            return true;
        }

        if diff == 0 && i < n && j < m
            && !a[i].is_ascii_digit() && !b[j].is_ascii_digit()
            && a[i] == b[j] {
            return Self::dfs(a, b, i + 1, j + 1, 0, seen);
        }

        false
    }

    pub fn possibly_equals(s1: String, s2: String) -> bool {
        let a = s1.as_bytes();
        let b = s2.as_bytes();
        let mut seen =
            vec![false; (a.len() + 1) * (b.len() + 1) * Self::WIDTH];

        Self::dfs(a, b, 0, 0, 0, &mut seen)
    }
}
