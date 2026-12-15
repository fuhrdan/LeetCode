# 1992. Find All Groups of Farmland

**Difficulty:** Medium  
**Topics:** Array, Matrix, Greedy  
**Problem:** [LeetCode 1992](https://leetcode.com/problems/find-all-groups-of-farmland/)

## Problem description

Given an `m x n` binary matrix `land`, find every rectangular group of
farmland. A `1` represents farmland and a `0` represents forest. Distinct
farmland groups are never adjacent horizontally or vertically.

Return one array `[r1, c1, r2, c2]` per group, containing its top-left and
bottom-right coordinates. The result may be returned in any order. If the
matrix has no farmland, return an empty array.

## Examples

| Input | Output |
| --- | --- |
| `[[1,0,0],[0,1,1],[0,1,1]]` | `[[0,0,0,0],[1,1,2,2]]` |
| `[[1,1],[1,1]]` | `[[0,0,1,1]]` |
| `[[0]]` | `[]` |

## Constraints

- `1 <= m, n <= 300`
- Every cell contains either `0` or `1`.
- Every farmland group is rectangular and distinct groups are not four-directionally adjacent.

## Approach: Greedy rectangle detection

1. Scan the matrix in row-major order.
2. When an unprocessed `1` is encountered at `(r, c)`, it is the top-left corner of a new rectangle.
3. Move right along the top edge to find its last column `c2`.
4. Move down along the left edge to find its last row `r2`.
5. Set all cells within the rectangle to `0` so the group is not processed again.
6. Append `[r, c, r2, c2]` to the result.

### Why it works

The first unprocessed farmland cell of a group encountered in row-major order
must be its top-left corner. Since groups are rectangular and cannot share an
edge, scanning right and down stops exactly at the group's boundaries. Clearing
that rectangle removes only cells belonging to the detected group and prevents
duplicate results. Continuing the scan finds every remaining group exactly once.

### Complexity analysis

Let `m` and `n` be the dimensions of the matrix and `k` the number of groups.

- **Time:** `O(m * n)`. The outer scan visits every cell. The total work of
  boundary discovery and rectangle clearing is bounded by the total farmland
  area, because groups are disjoint.
- **Auxiliary space:** `O(1)` excluding result storage and the supplied matrix.
- **Result storage:** `O(k)` for C++, Java and Rust (including temporary result
  references in Java). The original C solution preallocates `O(m * n)` slots
  for result pointers and column sizes, plus `O(k)` for coordinate arrays.

The implementations mark processed cells by modifying the matrix in place.
Rust takes ownership of the input vector, while C, C++ and Java modify the
caller's matrix. No recursion or separate visited matrix is required.

## Implementations

| Language | Source |
| --- | --- |
| C | [1992.c](1992.c) |
| C++ | [1992.cpp](1992.cpp) |
| Java | [1992.java](1992.java) |
| Rust | [1992.rs](1992.rs) |

Each source uses the expected LeetCode submission signature. The Rust source
assumes LeetCode supplies the `Solution` type. The C implementation retains
the original algorithm and allocation strategy; the caller frees each returned
coordinate array, the result pointer array and `returnColumnSizes`.
