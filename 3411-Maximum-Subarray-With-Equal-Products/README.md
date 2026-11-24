# LeetCode 3411 — Maximum Subarray With Equal Products

**Difficulty:** Easy  
**Problem:** https://leetcode.com/problems/maximum-subarray-with-equal-products/  
**Languages:** C, C++, Java, and Rust

## Problem

Given an array `nums` of positive integers, find the longest **contiguous subarray** for which:

```text
product(subarray) = gcd(subarray) × lcm(subarray)
```

Constraints: `2 <= nums.length <= 100` and `1 <= nums[i] <= 10`.

### Examples

| Input | Answer | Explanation |
| --- | ---: | --- |
| `[1,2,1,2,1,1,1]` | `5` | `[1,2,1,1,1]` works. |
| `[2,3,4,5,6]` | `3` | `[3,4,5]` works. |
| `[1,2,3,1,4,5,1]` | `5` | `[3,1,4,5,1]` works. |
| `[2,2]` | `2` | **Every two-element subarray** works, even with a shared factor. |

## Key mathematical insight

1. **Length 2:** For any two positive integers `a, b`, the identity `a × b = gcd(a,b) × lcm(a,b)` always holds. So the answer is **at least 2**.
2. **Length 3 or more:** A subarray works **if and only if every pair of elements is coprime** (their GCD is 1).

Why is the second rule true? For any prime `p`, let its exponents among the elements be `e1, e2, ..., em`. The exponent of `p` in:

- the product is `sum(ei)`;
- the GCD is `min(ei)`;
- the LCM is `max(ei)`.

For `m >= 3`, the equality `sum(ei) = min(ei) + max(ei)` holds exactly when **at most one** of the exponents is positive. If two elements share a prime, the product counts that prime too many times. This is precisely the requirement that the elements be pairwise coprime.

> Important: This reduction does **not** apply to length-2 subarrays. We initialize the answer to 2 to handle those separately.

## Approach: sliding window and prime bitmasks

Since all numbers are at most 10, the only primes that can appear are **2, 3, 5, 7**. Represent the prime factors of an integer with a four-bit mask:

| Number | Prime factors | Mask (binary) |
| --- | --- | --- |
| `1` | none | `0000` |
| `2` | 2 | `0001` |
| `3` | 3 | `0010` |
| `4` | 2 | `0001` |
| `5` | 5 | `0100` |
| `6` | 2, 3 | `0011` |
| `7` | 7 | `1000` |
| `8` | 2 | `0001` |
| `9` | 3 | `0010` |
| `10` | 2, 5 | `0101` |

Maintain a sliding window `[left, right]` such that **no prime appears in two elements**. `used` is the bitwise OR of the prime masks in the window.

For each new number:

1. Compute its factor mask `mask`.
2. While `(used & mask) != 0`, remove the leftmost window element's mask and advance `left`.
3. Add `mask` to `used`, and update the longest-window answer.
4. Return at least `2`, because every length-2 subarray is product equivalent.

Removing mask bits via `used &= ~primeMask(nums[left])` is safe because the window invariant ensures each prime occurs in **at most one** element.

### Pseudocode

```text
left = 0
used = 0
best = 2
for right = 0 to n-1:
    mask = primeMask(nums[right])
    while used & mask != 0:
        used &= ~primeMask(nums[left])
        left++
    used |= mask
    best = max(best, right - left + 1)
return best
```

## Correctness

The window always contains pairwise coprime elements: if the next element shares a prime with the window, we remove elements from the left until there is no shared prime. Because every pairwise-coprime subarray ending at `right` must begin after the last conflicting element, the resulting window is the **longest valid pairwise-coprime subarray ending at `right`**. We inspect all right endpoints and therefore find the maximum length among such subarrays. The mathematical insight proves that these are exactly the product-equivalent subarrays of length at least 3; taking the maximum with 2 covers every product-equivalent subarray of length 2. Thus the returned answer is optimal.

## Complexity

- **Time:** `O(n)` — each index enters and leaves the sliding window at most once; the factor mask checks a constant four primes.
- **Extra space:** `O(1)` — just a few integers and masks; no arrays or factor lists are allocated.

## File layout

All files are at the **top level of the ZIP**, with no language-specific subfolders:

```text
README.md
solution.c
solution.cpp
Solution.java
solution.rs
test_cases.md
verify.py
```

## LeetCode submission

Open the problem and select the appropriate language; paste only the matching solution file (no `main` function needed):

| Language | File | LeetCode entry point |
| --- | --- | --- |
| C | `solution.c` | `int maxLength(int* nums, int numsSize)` |
| C++ | `solution.cpp` | `int Solution::maxLength(vector<int>& nums)` |
| Java | `Solution.java` | `int Solution.maxLength(int[] nums)` |
| Rust | `solution.rs` | `Solution::max_length(nums: Vec<i32>) -> i32` |

## Local verification

Run `python3 verify.py` from the extracted directory. The script requires only the Python standard library; it compiles and tests the languages for which toolchains are installed (`gcc`, `g++`, `javac`/`java`, and `rustc`). It compares outputs against a **direct product/GCD/LCM reference implementation**, tests exhaustive short arrays, and includes seeded random and boundary cases. The driver programs and executables are generated in a temporary directory and do not change the solution files.
