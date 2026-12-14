class Solution {
    private int countDirection(int[][] grid, boolean fromTop) {
        int rows = grid.length;
        int cols = grid[0].length;
        int[] previous = new int[cols];
        int[] current = new int[cols];
        int total = 0;

        for (int step = 0; step < rows; step++) {
            int r = fromTop ? step : rows - 1 - step;
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0) {
                    current[c] = 0;
                    continue;
                }
                int height = 1;
                if (c > 0 && c + 1 < cols) {
                    height += Math.min(previous[c - 1],
                                       Math.min(previous[c], previous[c + 1]));
                }
                current[c] = height;
                total += height - 1;
            }
            int[] temp = previous;
            previous = current;
            current = temp;
        }
        return total;
    }

    public int countPyramids(int[][] grid) {
        return countDirection(grid, false) + countDirection(grid, true);
    }
}
