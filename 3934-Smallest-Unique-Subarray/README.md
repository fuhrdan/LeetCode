# LeetCode 3934 — Smallest Unique Subarray

[![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)](https://leetcode.com/problems/smallest-unique-subarray/)
![Languages](https://img.shields.io/badge/Languages-C%20%7C%20C%2B%2B%20%7C%20Java%20%7C%20Rust-blue)

**Problem:** [3934. Smallest Unique Subarray](https://leetcode.com/problems/smallest-unique-subarray/)  
**Technique:** Suffix array (prefix doubling + counting sort) and Kasai's LCP algorithm.

## Problem

Given a nonempty array `nums` of positive integers, find the **shortest contiguous subarray** that appears **exactly once** in `nums`. Two subarrays are equal if their lengths and corresponding elements match. Return the length of the shortest such subarray.

**Constraints**

- `1 <= nums.length <= 100,000`
- `1 <= nums[i] <= 100,000`

### Examples

| `nums` | Answer | Reason |
| --- | ---: | --- |
| `[3,3,3]` | `3` | Every shorter run of `3`s occurs more than once. |
| `[2,1,2,3,3]` | `1` | `[1]` appears once. |
| `[1,1,2,2,1]` | `2` | Neither `[1]` nor `[2]` is unique, but `[1,1]` is. |

## Approach: shortest unique prefix among all suffixes

A **suffix** starting at index `i` is `nums[i..n-1]`. A subarray starting at `i` is a prefix of that suffix.

Build the suffix array `sa`, which lists every starting index in **lexicographic order** of the suffixes. Then build the longest common prefix array `lcp`, with:

- `lcp[r] = LCP(nums[sa[r-1]..], nums[sa[r]..])` for `r > 0`
- `lcp[0] = 0`

For a suffix at suffix-array position `r`, the **longest prefix shared with any other suffix** must be shared with one of its *immediate neighbors* in lexicographic order:

```
shared = max(lcp[r], lcp[r+1])
needed = shared + 1
```

Use `0` for the missing neighbor at either boundary. `needed` is the length of the **shortest unique subarray starting at** `sa[r]`, but only if `needed <= n - sa[r]`. Otherwise, this suffix has no unique prefix: the suffix itself is a prefix of another longer suffix.

Compute the minimum feasible `needed` over all suffixes.

### Worked example: `[3,3,3]`

Sorted suffixes and their starting indices:

| Suffix-array rank | Start index | Suffix | LCP with previous | Maximum neighboring LCP | Shortest unique prefix |
| ---: | ---: | --- | ---: | ---: | --- |
| 0 | 2 | `[3]` | 0 | 1 | None (would need length 2) |
| 1 | 1 | `[3,3]` | 1 | 2 | None (would need length 3) |
| 2 | 0 | `[3,3,3]` | 2 | 2 | Length **3** |

Therefore, the answer is **3**.

## Building the suffix array efficiently

The implementations use **prefix doubling**:

1. Initialize suffix ranks from the integer values (`nums[i]`). Rank 0 represents the position past the end of the array.
2. For widths `1, 2, 4, 8, ...`, sort indices by the rank pair `(rank[i], rank[i + width])`, with out-of-range second ranks treated as `0`.
3. Sort the pairs in linear time per round using **two stable counting sorts**: first the second component, then the first.
4. Assign fresh consecutive ranks to distinct pairs. Stop when all suffixes have distinct ranks or the width reaches the array length.
5. Compute adjacent suffix LCPs using **Kasai's algorithm**, which runs in linear time.

No probabilistic rolling hashes are used; identical subarrays are recognized exactly.

## Correctness argument

**Lemma 1 — Adjacent suffixes suffice.** In lexicographic order, all suffixes with a given prefix occur in one contiguous interval. If a suffix shares a prefix of length `L` with any other suffix, at least one of its immediate suffix-array neighbors also shares at least `L` elements. Hence the largest overlap with any other suffix is `max(lcp[r], lcp[r+1])`.

**Lemma 2 — Minimum unique prefix.** Let that maximum overlap be `q`. Every prefix of length at most `q` occurs at least twice. A prefix of length `q+1`, if it fits within the suffix, cannot occur in any other suffix; otherwise the maximum overlap would be at least `q+1`. Thus `q+1` is the smallest valid unique subarray length starting there.

**Theorem.** Every nonempty subarray starts at some suffix position, and the algorithm checks the minimum unique prefix for every suffix. Taking the smallest feasible length therefore returns exactly the minimum length of a subarray appearing once in `nums`. Such a prefix always exists: the complete array at start index 0 occurs only once.

## Complexity

Let `n = nums.length` and `M = max(nums)`.

| Phase | Time |
| --- | --- |
| Initialize ranks/counting storage | `O(n + M)` |
| Prefix-doubling radix sorts | `O(n log n + M)` |
| Kasai LCP construction | `O(n)` |
| Find shortest feasible unique prefix | `O(n)` |
| **Total** | **`O(n log n + M)`** |

**Auxiliary memory:** `O(n + M)` for suffix indices, ranks, temporary arrays, LCP, and counting storage.

For the given constraints, both `n` and `M` are at most 100,000.

## Files — all at the ZIP root

| File | Purpose | LeetCode entry point |
| --- | --- | --- |
| `solution.c` | C implementation | `int smallestUniqueSubarray(int* nums, int numsSize)` |
| `solution.cpp` | C++ implementation | `Solution::smallestUniqueSubarray(vector<int>& nums)` |
| `Solution.java` | Java implementation | `Solution.smallestUniqueSubarray(int[] nums)` |
| `solution.rs` | Rust implementation | `Solution::smallest_unique_subarray(Vec<i32>)` |
| `test_cases.md` | Examples and edge/stress coverage | — |
| `verify.py` | Compiles and checks all available languages | — |
| `README.md` | This GitHub-ready explanation | — |

All submissions are standalone for the corresponding LeetCode editor. There is **no `main` method** in the solution files: LeetCode provides its own harness. In particular, the Rust version assumes LeetCode's predefined `Solution` type.

## Local verification

With Python 3 and any of `gcc`, `g++`, `javac`, or `rustc` installed:

```bash
python3 verify.py
```

The script builds temporary harnesses for the available compilers, runs a common set of test inputs, and compares outputs against independently computed expected answers. It reports skipped languages explicitly and creates **no language subfolders or compiled artifacts** in this repository.

The suite includes 4,297 test arrays, including exhaustive arrays of lengths 1–7 over `{1,2,3}`, 1,000 deterministic random cases checked by a brute-force reference, and six length-100,000 stress cases. The reference uses exact tuple comparison, so it does not share the suffix-array logic.

**Verification environment:** C, C++, and Java have been compiled and passed all 4,297 cases. Rust is provided but was not compiled in the creation environment because `rustc` was not installed; run `verify.py` on a machine with Rust to verify it.

## Add to GitHub

Put these files together inside your desired LeetCode problem directory, commit them, and push:

```bash
git add .
git commit -m "Add LeetCode 3934 solutions in C, C++, Java, and Rust"
git push
```

No external dependencies are required by the solutions.
