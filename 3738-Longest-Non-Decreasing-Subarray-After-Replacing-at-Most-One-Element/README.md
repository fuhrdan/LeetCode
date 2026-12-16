# 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element

**Difficulty:** Medium  
**Topics:** Array, Greedy, Dynamic Programming  
**Problem:** [LeetCode 3738](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/)

## Problem description

Given an integer array `nums`, you may replace at most one element with any
integer. Find the maximum possible length of a contiguous non-decreasing
subarray after that optional replacement. Equal neighboring values are allowed.

## Examples

| Input | Output |
| --- | --- |
| `[1,2,3,1,2]` | `4` |
| `[2,2,2,2,2]` | `5` |
| `[5,4,3]` | `2` |
| `[7]` | `1` |
| `[1,2,0,3,4]` | `5` |
| `[1,2,9,3,4]` | `5` |

## Constraints

- `1 <= nums.length <= 100000`
- `-1000000000 <= nums[i] <= 1000000000`

## Approach: Scan maximal non-decreasing runs

A run is a maximal contiguous non-decreasing segment. Scan the array once,
tracking the start of the previous run and the start/end of the current run.

For every run:

1. Its original length is a valid candidate without replacement.
2. If it does not cover the entire array, an adjacent element exists and can
   be replaced to extend the run by one.
3. At the boundary between two consecutive runs, consider joining both runs.
   Let `s` be the start of the current run, `L` the left run length and
   `R` the current run length:
   - Replace the last element of the left run: possible if
     `L == 1 || nums[s-2] <= nums[s]`.
   - Replace the first element of the right run: possible if
     `R == 1 || nums[s-1] <= nums[s+1]`.
   - If either condition is satisfied, the combined length `L + R` is valid.
4. Keep the maximum candidate across all runs.

The comparisons deliberately use short-circuit OR: when a run has length
one, the corresponding neighboring index is not evaluated.

## Why it works

A decrease inside the desired subarray must have one of its endpoints
replaced. One replacement cannot repair two distinct decreases unless they
share the replaced element. In that case the original triple is strictly
decreasing, and the unchanged outer elements are in the wrong order, so it
is impossible to repair both. Therefore a valid subarray can cross at most
one original run boundary.

If it crosses no boundary, it fits within an original run. If it crosses one,
the replacement must be one of the two entries at that boundary. The two
conditions above test whether the replacement can be chosen between its
unchanged neighbors, allowing both full runs to be joined. When neither
condition holds, the only possibility is to omit all but the replaced entry
from one side, extending the opposite run by at most one element. All such
extensions are already considered.

Consequently the algorithm considers an achievable candidate at least as long
as every possible optimal subarray, and returns exactly the optimum.

## Complexity

- **Time:** O(n), each maximal run is visited once.
- **Auxiliary space:** O(1), only a fixed number of scalar variables are used.
- **Input mutation:** None in any implementation.

## Implementations

| Language | File |
| --- | --- |
| C | [3738.c](3738.c) |
| C++ | [3738.cpp](3738.cpp) |
| Java | [3738.java](3738.java) |
| Rust | [3738.rs](3738.rs) |

All implementations use LeetCode submission signatures. The Rust file assumes
LeetCode provides the `Solution` type.
