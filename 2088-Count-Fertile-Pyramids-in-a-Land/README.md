# LeetCode 2088 — Count Fertile Pyramids in a Land

**Difficulty:** Hard  
**Problem:** https://leetcode.com/problems/count-fertile-pyramids-in-a-land/

## Problem

Given an `m × n` binary grid, count all **pyramidal** and **inverse pyramidal** plots. Each plot must have height **at least 2** and consist entirely of fertile (`1`) cells. For each successive row away from its apex, the plot expands by one cell on both sides. Different heights and apex locations count as distinct plots.

**Constraints:** `1 ≤ m, n ≤ 1000`; `m × n ≤ 100000`; `grid[r][c] ∈ {0, 1}`.

### Examples

| Grid | Result |
| --- | ---: |
| `[[0,1,1,0],[1,1,1,1]]` | `2` |
| `[[1,1,1],[1,1,1]]` | `2` |
| `[[1,1,1,1,0],[1,1,1,1,1],[1,1,1,1,1],[0,1,0,0,1]]` | `13` |

## Approach — rolling dynamic programming (two directions)

For a fertile cell `(r, c)`, define `height[r][c]` as the **maximum height** of a valid triangle whose apex is `(r, c)` and that expands into rows we have already processed.

For an ordinary (downward) pyramid, iterate **bottom to top**. For an inverse (upward) pyramid, iterate **top to bottom**. In either traversal, the row immediately toward the base is represented by `previous`:

```text
if grid[r][c] == 0:
    current[c] = 0
else if c == 0 or c == n-1:
    current[c] = 1
else:
    current[c] = 1 + min(previous[c-1], previous[c], previous[c+1])

answer += max(0, current[c] - 1)
```

At each row, swap `previous` and `current` (two arrays of length `n`). **Do not sum heights of 1**: a height-1 plot has only one cell and is not counted. Every maximal plot of height `h` provides exactly `h - 1` qualifying plots with heights `2, 3, ..., h`.

### Why the recurrence works

For a fertile apex `(r, c)` to support height `h > 1`, the next row toward the base must support three height-`h - 1` pyramids with apexes at columns `c-1`, `c`, and `c+1`. Together, those three smaller triangles cover exactly the needed cells below the apex. Therefore the tallest possible triangle at `(r, c)` is one plus the **minimum** of their heights. Boundary cells cannot be apexes of height-2 plots, so their height is 1 when fertile.

By induction over the processed rows, the recurrence gives the maximum possible height for each apex. Counting every height from 2 through that maximum counts each valid pyramid exactly once; computing both directions counts both types.

### Complexity

Let `m` be the number of rows and `n` the number of columns:

- **Time:** `O(m × n)` — two passes, constant work per cell.
- **Auxiliary space:** `O(n)` — two rolling arrays of length `n`; the input is not modified.

## Files

All files are at the **ZIP archive root** (no per-language directories):

| File | Purpose |
| --- | --- |
| `solution.c` | C — `int countPyramids(int** grid, int gridSize, int* gridColSize)` |
| `solution.cpp` | C++ — `Solution::countPyramids(vector<vector<int>>& grid)` |
| `Solution.java` | Java — `Solution.countPyramids(int[][] grid)` |
| `solution.rs` | Rust — `Solution::count_pyramids(Vec<Vec<i32>>)` |
| `test_cases.md` | Expected results and edge-case coverage |
| `verify.py` | Multi-language local verification and independent reference oracle |
| `README.md` | This GitHub-ready guide |

## Run tests

From this directory:

```bash
python3 verify.py
```

The test runner uses `gcc`, `g++`, `javac`/`java`, and `rustc` if present. Missing toolchains are explicitly marked as skipped. Each tested implementation is compared with an **independent brute-force/row-prefix oracle**, including generated inputs. All compilation happens in a temporary directory.

## LeetCode submission

Copy **only the relevant source file's content** into the corresponding LeetCode editor. The provided class/function names match LeetCode's expected signatures. The test runners are deliberately separate and aren't part of the submitted code.
