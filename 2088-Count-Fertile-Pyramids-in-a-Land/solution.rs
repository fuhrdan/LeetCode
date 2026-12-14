impl Solution {
    fn count_direction(grid: &[Vec<i32>], from_top: bool) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        let mut previous = vec![0_i32; cols];
        let mut current = vec![0_i32; cols];
        let mut total = 0_i32;

        for step in 0..rows {
            let r = if from_top { step } else { rows - 1 - step };
            for c in 0..cols {
                if grid[r][c] == 0 {
                    current[c] = 0;
                    continue;
                }
                let mut height = 1;
                if c > 0 && c + 1 < cols {
                    height += previous[c - 1]
                        .min(previous[c])
                        .min(previous[c + 1]);
                }
                current[c] = height;
                total += height - 1;
            }
            std::mem::swap(&mut previous, &mut current);
        }
        total
    }

    pub fn count_pyramids(grid: Vec<Vec<i32>>) -> i32 {
        Self::count_direction(&grid, false) + Self::count_direction(&grid, true)
    }
}
