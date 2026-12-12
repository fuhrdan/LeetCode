# LeetCode 3732 — Maximum Product of Three Elements After One Replacement

**Difficulty:** Medium  
**Problem:** https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/

## Problem summary

Given an integer array `nums` with at least three elements, **replace exactly one** array entry with an integer in the inclusive range `[-100000, 100000]`. Afterward, choose three **distinct indices** to maximize the product of their values. Return the maximum attainable product.

**Constraints:** `3 <= nums.length <= 100000`; `-100000 <= nums[i] <= 100000`.

| Input | Output |
| --- | ---: |
| `[-5, 7, 0]` | `3500000` |
| `[-4, -2, -1, -3]` | `1200000` |
| `[0, 10, 0]` | `0` |

## Optimal solution: two largest absolute values

Let `M = 100000`. Find the two elements with the largest **absolute magnitudes** (at different indices), `largest` and `second`.

The maximum product is:

```text
answer = M * largest * second
```

It is always possible to use those two existing elements and **replace a third index** (the array has at least three entries). Choose `+M` if the two original values have a positive product and `-M` if their product is negative. The resulting product is nonnegative and has magnitude `M * largest * second`.

### Implementation steps

1. Start `largest = 0` and `second = 0`.
2. Scan each value and compute its absolute magnitude.
3. If it is at least `largest`, move `largest` into `second` and update `largest`; otherwise, update `second` if the current value is greater.
4. Return `100000 * largest * second`, using **64-bit integer arithmetic**.

The `>=` comparison preserves duplicate largest magnitudes (e.g. `[100000, -100000, 0]`). The algorithm does not modify `nums`.

## Correctness proof

Let `A` be the largest absolute magnitude of an input element and `B` the second-largest magnitude at a **different index**. Every original or replacement value has absolute magnitude at most `M`.

**Upper bound:** For any three selected values in the modified array, there are at most two selected original values and one replacement, or all three are original. In either case, the absolute product cannot exceed `M * A * B` (for three originals, take the pair with the two largest absolute magnitudes; the remaining value has magnitude at most `M`). Consequently, the signed product also cannot exceed this bound.

**Achievability:** Keep the two original indices with absolute magnitudes `A` and `B`. Because there are at least three indices, replace a third index with `+M` or `-M` to make their triple product nonnegative. This realizes exactly `M * A * B` (or zero if either magnitude is zero).

Thus the algorithm returns the maximum possible product.

## Complexity

- **Time:** `O(n)` — a single array scan.
- **Auxiliary space:** `O(1)` — two counters and a temporary value.
- **Numeric safety:** The maximum result is `100000^3 = 1,000,000,000,000,000` (`10^15`), which requires a 64-bit type (`long long`, `long`, `i64`).

## Files — all at the ZIP root

| File | Language | LeetCode entry point |
| --- | --- | --- |
| `solution.c` | C | `long long maxProduct(int* nums, int numsSize)` |
| `solution.cpp` | C++ | `long long Solution::maxProduct(vector<int>& nums)` |
| `Solution.java` | Java | `long Solution.maxProduct(int[] nums)` |
| `solution.rs` | Rust | `i64 Solution::max_product(Vec<i32>)` |
| `test_cases.md` | Documentation | Examples, boundaries, test plan |
| `verify.py` | Python 3 | Compiles available compilers and runs the test suite |

Copy **only** the language solution into its corresponding LeetCode editor. No `main()` function is required in these submission files.

## Verify locally

Run from the extracted folder:

```bash
python3 verify.py
```

The script checks available compilers (`gcc`, `g++`, `javac`/`java`, and `rustc`), builds small temporary drivers, and compares every returned result against independent expected answers. A missing compiler is reported as **skipped**, not passed. No compiled files are left in this folder.

## GitHub

The ZIP has a **flat layout**: the source files, documentation, and verification script are all in the archive's main directory, with no per-language subfolders.
