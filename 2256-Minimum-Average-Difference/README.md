# 2256. Minimum Average Difference

**Difficulty:** Medium  
**Problem:** https://leetcode.com/problems/minimum-average-difference/  
**Languages:** C · C++ · Java · Rust

## Problem

For each index `i` of a 0-indexed array `nums` of non-negative integers, compute:

- the **floor** of the average of `nums[0..=i]`, and
- the **floor** of the average of `nums[i+1..n]` (or `0` if that suffix is empty).

The average difference at `i` is the absolute difference of those averages. Return the **smallest index** having the minimum average difference.

**Constraints:** `1 <= nums.length <= 100000`, `0 <= nums[i] <= 100000`.

## Examples

| Input | Output | Explanation |
| --- | ---: | --- |
| `[2,5,3,9,5,3]` | `3` | Prefix average at index 3 is `19 / 4 = 4`; suffix average is `8 / 2 = 4`, so difference is 0. |
| `[0]` | `0` | An empty suffix has average 0. |
| `[1,2]` | `0` | Both indices give difference 1; choose the smaller index. |

## Approach: running prefix and total sums

1. Calculate `total = sum(nums)` once.
2. Scan the array from left to right, maintaining `prefix = sum(nums[0..=i])`.
3. At index `i`, calculate:

   ```text
   leftAverage  = prefix / (i + 1)
   rightCount   = n - i - 1
   rightAverage = (total - prefix) / rightCount, if rightCount > 0
                  0, otherwise
   difference   = abs(leftAverage - rightAverage)
   ```

   Here `/` means **integer division**. Because all values are non-negative, integer division equals flooring.
4. Update the result only if `difference` is **strictly smaller** than the best value seen. This returns the smallest index in case of a tie.

### Why 64-bit sums matter

`100000` elements can each equal `100000`, so their sum can be `10,000,000,000`, which exceeds a signed 32-bit integer. The C/C++ implementations use `long long`, Java uses `long`, and Rust uses `i64` for all sums and average arithmetic.

### Correctness proof

Before processing index `i`, `total` is the sum of the entire array. After adding `nums[i]` to `prefix`, `prefix` is exactly the sum through `i`; `total - prefix` is exactly the sum after `i`. Dividing each sum by its number of elements computes the required floored averages, with the empty suffix handled separately. Hence `difference` is the correct average difference for index `i`.

The algorithm checks every index once. It changes `bestIndex` only on a strictly smaller difference, so at termination it holds a minimum-difference index, and no later equal-difference index can replace an earlier one. Therefore, the returned index is the smallest index with minimum average difference.

## Complexity

- **Time:** `O(n)` — one pass for the total and one pass to evaluate indices.
- **Auxiliary space:** `O(1)` — a fixed number of scalar variables.

## Package contents

All files live at the **root of the ZIP**, with **no language subfolders**:

| File | Purpose |
| --- | --- |
| `solution.c` | C: `int minimumAverageDifference(int* nums, int numsSize)` |
| `solution.cpp` | C++: `Solution::minimumAverageDifference(vector<int>& nums)` |
| `Solution.java` | Java: `Solution.minimumAverageDifference(int[] nums)` |
| `solution.rs` | Rust: `Solution::minimum_average_difference(Vec<i32>)` |
| `test_cases.md` | Example and edge-case descriptions |
| `verify.py` | Builds and tests each available language against reference results |

Copy the **contents** of the relevant source file into the corresponding LeetCode editor. The source files intentionally omit `main` because LeetCode provides its own test harness. In particular, the Rust code expects LeetCode's built-in `Solution` type.

## Local verification

From the extracted directory:

```bash
python3 verify.py
```

The script uses available `gcc`, `g++`, `javac`/`java`, and `rustc` installations, builds temporary runners outside the project folder, and compares results with Python reference implementations. Languages whose toolchains are not installed are reported as **skipped** rather than passed. Nonzero exit status indicates a build failure, mismatch, or that no toolchain was available.

Tests include official examples, ties, zero values, maximal values, randomized arrays, and maximum-length stress cases. See [test_cases.md](test_cases.md).
