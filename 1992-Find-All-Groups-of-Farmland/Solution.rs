impl Solution {
    pub fn find_farmland(land: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let m = land.len();
        let n = land[0].len();
        let mut result = Vec::new();

        for r in 0..m {
            for c in 0..n {
                if land[r][c] == 0 {
                    continue;
                }

                // Skip cells that are not top-left corners.
                if r > 0 && land[r - 1][c] == 1 {
                    continue;
                }

                if c > 0 && land[r][c - 1] == 1 {
                    continue;
                }

                let mut r2 = r;
                let mut c2 = c;

                while r2 + 1 < m && land[r2 + 1][c] == 1 {
                    r2 += 1;
                }

                while c2 + 1 < n && land[r][c2 + 1] == 1 {
                    c2 += 1;
                }

                result.push(vec![
                    r as i32,
                    c as i32,
                    r2 as i32,
                    c2 as i32,
                ]);
            }
        }

        result
    }
}