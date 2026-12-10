# LeetCode 402 — Remove K Digits

**Difficulty:** Medium  
**Problem:** https://leetcode.com/problems/remove-k-digits/

## Problem

Given a decimal string `num` representing a nonnegative integer and an integer `k`, remove **exactly `k` digits** while preserving the order of the remaining digits. Return the smallest possible value as a string, without leading zeros. If nothing remains (or all remaining digits are zero), return `"0"`.

**Constraints:** `1 <= k <= num.length <= 100000`. The input contains only decimal digits and has no leading zeros except when the entire string is `"0"`.

### Examples

| `num` | `k` | Answer | Why |
| --- | ---: | --- | --- |
| `"1432219"` | 3 | `"1219"` | Delete `4`, `3`, and one `2`. |
| `"10200"` | 1 | `"200"` | Remove the first `1`; strip leading zero. |
| `"10"` | 2 | `"0"` | All digits are removed. |
| `"10001"` | 1 | `"1"` | The leading `1` is removed, leaving `"0001"`. |

## Approach — Monotonic increasing stack

Scan the input digits from left to right, using a stack to hold the digits we keep:

1. While we still need to delete digits and the last kept digit is **larger** than the incoming digit, pop that larger digit. Removing a larger earlier digit produces a smaller number.
2. Append the incoming digit.
3. After reading all digits, if any deletions remain, delete them from the **right** (the surviving sequence is nondecreasing).
4. Remove leading zeros; if the result is empty, return `"0"`.

For `"1432219"`, `k = 3`:

- Read `1`, `4`: stack is `14`.
- See `3`: pop `4` (two deletions left), stack becomes `13`.
- See `2`: pop `3` (one deletion left), stack becomes `12`.
- See the next `2`: keep it; stack becomes `122`.
- See `1`: pop the last `2` (no deletions left), stack becomes `121`.
- Append `9`: final answer `1219`.

**Important:** Never strip leading zeros *before* completing the deletions, because even a zero may count as one of the `k` removed positions.

### Correctness sketch

For a fixed number of retained digits, a smaller digit at the first differing position yields a smaller numeric result. When a new digit `d` is smaller than the last kept digit `x` and deletions remain, keeping `x` before `d` would make that earliest differing position larger than deleting `x`; therefore some optimal solution can remove `x`. The stack applies this safe exchange repeatedly. If deletions remain after scanning, its surviving digits are nondecreasing; removing from the right preserves the smallest possible prefix. Thus the algorithm produces the lexicographically smallest retained sequence of the required length, which is also the smallest numeric result after normalizing leading zeros.

## Complexity

Let `n = num.length`.

- **Time:** `O(n)`; each digit is pushed once and popped at most once.
- **Auxiliary space:** `O(n)` for the stack or output buffer.

This handles 100,000-digit inputs without integer conversion or recursion.

## Package contents

All files live at the **ZIP root**—no language-specific subdirectories.

| File | LeetCode entry point |
| --- | --- |
| `solution.c` | `char* removeKdigits(char* num, int k)` |
| `solution.cpp` | `Solution::removeKdigits(string num, int k)` |
| `Solution.java` | `Solution.removeKdigits(String num, int k)` |
| `solution.rs` | `Solution::remove_kdigits(String num, i32)` |
| `test_cases.md` | Human-readable examples and edge cases |
| `verify.py` | Compile and run cross-language test suite |

**C ownership:** The C function returns a dynamically allocated, null-terminated string. The caller is responsible for freeing it, matching LeetCode's C interface.

## Run verification

From the extracted directory:

```bash
python3 verify.py
```

The script uses whatever toolchains are present (`gcc`, `g++`, Java JDK, and/or `rustc`). Missing toolchains are reported as **SKIP**, not as passing. The tests include the official examples, exhaustively generated small strings checked by brute force, randomized cases, and 100,000-digit stress cases.

## Submit to LeetCode

Copy the contents of the corresponding solution file into the LeetCode editor for that language. Do not paste `verify.py` or its runner code into LeetCode.
