# LeetCode 2124 — Check if All A's Appears Before All B's

[View problem on LeetCode](https://leetcode.com/problems/check-if-all-as-appears-before-all-bs/) · **Difficulty:** Easy

## Problem

Given a string `s` containing only `'a'` and `'b'`, return `true` if every `'a'` appears **before** every `'b'`, and `false` otherwise. A string made of only `'a'` or only `'b'` is valid.

### Examples

| Input | Output | Explanation |
| --- | --- | --- |
| `"aaabbb"` | `true` | Every `a` comes before every `b`. |
| `"abab"` | `false` | An `a` occurs after a `b`. |
| `"bbb"` | `true` | There are no `a` characters. |

**Constraints:** `1 <= s.length <= 100`; each character is either `'a'` or `'b'`.

## Solution: Single Pass

Read the characters from left to right while tracking whether we have already seen a `'b'`:

1. Start with `seenB = false`.
2. When the current character is `'b'`, set `seenB = true`.
3. If the current character is `'a'` **and** `seenB == true`, return `false` immediately.
4. If the scan finishes, return `true`.

Equivalently, the input is valid exactly when it **does not contain** the substring `"ba"`. The single-pass solution uses constant extra space and illustrates the ordering invariant directly.

### Dry run

Input: `"aabbab"`

| Character | `seenB` after processing | Result |
| --- | --- | --- |
| `a` | `false` | Continue |
| `a` | `false` | Continue |
| `b` | `true` | Continue |
| `b` | `true` | Continue |
| `a` | `true` | Return `false` |

## Correctness

If the algorithm returns `false`, it encountered an `a` after previously seeing a `b`, which violates the required order. Conversely, suppose the string violates the requirement: at least one `b` occurs before some later `a`. By the time the algorithm reaches that `a`, `seenB` is true, so it must return `false`. Otherwise it returns `true`, and all `a` characters appear before all `b` characters. Therefore the algorithm is correct.

## Complexity

- **Time:** `O(n)`, where `n = s.length`, because we inspect each character at most once.
- **Extra space:** `O(1)`, because we store only one Boolean flag.

## Repository Contents

All files are in the ZIP's **main directory** (no `C/`, `C++/`, `Java/`, or `Rust/` subfolders):

| File | Purpose | LeetCode signature |
| --- | --- | --- |
| `solution.c` | C submission | `bool checkString(char *s)` |
| `solution.cpp` | C++ submission | `bool Solution::checkString(string s)` |
| `Solution.java` | Java submission | `boolean Solution.checkString(String s)` |
| `solution.rs` | Rust submission | `Solution::check_string(s: String) -> bool` |
| `test_cases.md` | Handpicked examples and edge cases | — |
| `verify.py` | Local validation for available compilers | — |

Each solution file is ready to paste directly into the corresponding LeetCode editor. C includes the required `stdbool.h`; the other languages use the expected LeetCode `Solution` type. The Rust judge supplies `struct Solution`; the local test harness declares it.

## Run the Tests

With Python 3 installed, extract the ZIP, open a terminal in its directory, and run:

```bash
python verify.py
```

The script tests each available compiler (GCC, G++, Java, Rust), including all `a`/`b` strings of lengths 1–9 and length-100 boundary cases. A language whose compiler is not installed will be reported as **SKIPPED**, not **PASSED**.

## GitHub

Copy these files directly into your problem directory in your LeetCode repository. No third-party dependencies or build system are needed for the solutions.
