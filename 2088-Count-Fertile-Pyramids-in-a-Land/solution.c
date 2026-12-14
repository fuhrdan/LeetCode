#include <stdlib.h>

/* Count one orientation using O(columns) rolling DP storage. */
static int count_direction(int **grid, int rows, int cols, int from_top) {
    int *previous = (int *)calloc((size_t)cols, sizeof(int));
    int *current = (int *)calloc((size_t)cols, sizeof(int));
    if (previous == NULL || current == NULL) {
        free(previous);
        free(current);
        return 0; /* LeetCode constraints allow the allocation. */
    }

    int total = 0;
    for (int step = 0; step < rows; ++step) {
        int r = from_top ? step : rows - 1 - step;
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == 0) {
                current[c] = 0;
                continue;
            }

            int height = 1;
            if (c > 0 && c + 1 < cols) {
                int minimum = previous[c - 1];
                if (previous[c] < minimum) minimum = previous[c];
                if (previous[c + 1] < minimum) minimum = previous[c + 1];
                height += minimum;
            }
            current[c] = height;
            total += height - 1; /* All valid heights from 2 through height. */
        }
        int *swap = previous;
        previous = current;
        current = swap;
    }

    free(previous);
    free(current);
    return total;
}

int countPyramids(int **grid, int gridSize, int *gridColSize) {
    if (gridSize <= 0 || gridColSize[0] <= 0) return 0;
    int cols = gridColSize[0];
    return count_direction(grid, gridSize, cols, 0)
         + count_direction(grid, gridSize, cols, 1);
}
