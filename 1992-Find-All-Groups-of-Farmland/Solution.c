/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** findFarmland(int** land, int landSize, int* landColSize, int* returnSize, int** returnColumnSizes) {
     int m = landSize;
    int n = landColSize[0];

    int maxGroups = m * n;                     /* loose upper bound, always enough */
    int** res = (int**)malloc(sizeof(int*) * maxGroups);
    *returnColumnSizes = (int*)malloc(sizeof(int) * maxGroups);

    int count = 0;

    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (land[r][c] != 1)
                continue;

            /* top-left corner is (r, c) */
            int r2 = r, c2 = c;

            /* find right edge of the group */
            while (c2 + 1 < n && land[r][c2 + 1] == 1)
                c2++;

            /* find bottom edge of the group */
            while (r2 + 1 < m && land[r2 + 1][c] == 1)
                r2++;

            /* erase the rectangle so it isn't reported again */
            for (int i = r; i <= r2; i++)
                for (int j = c; j <= c2; j++)
                    land[i][j] = 0;

            int* group = (int*)malloc(sizeof(int) * 4);
            group[0] = r;
            group[1] = c;
            group[2] = r2;
            group[3] = c2;

            res[count] = group;
            (*returnColumnSizes)[count] = 4;
            count++;
        }
    }

    *returnSize = count;
    return res;   
}