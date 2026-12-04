# LeetCode 3884 — First Matching Character From Both Ends

**Difficulty:** Easy  
**Problem:** https://leetcode.com/problems/first-matching-character-from-both-ends/

## Problem

Given a lowercase string `s` of length `n`, return the smallest zero-based index `i` for which `s[i] == s[n - 1 - i]`. Return `-1` if no such index exists.

**Constraints:** `1 <= n <= 100`; every character is a lowercase English letter.

### Examples

| `s` | Output | Explanation |
| --- | ---: | --- |
| `"abcacbd"` | `1` | The characters at indices 1 and 5 are both `b`. |
| `"abc"` | `1` | The middle character matches itself. |
| `"abcdab"` | `-1` | All mirrored pairs differ. |

## Algorithm — two pointers

Start at the two ends of the string and compare mirrored characters. Walk inward and return the left index as soon as the characters match. If all mirrored pairs differ, return `-1`.

Equivalently, for `i = 0, 1, ..., ceil(n / 2) - 1`, compare `s[i]` with `s[n - i - 1]`.

```text
n = length(s)
for i from 0 to ceil(n / 2) - 1:
    if s[i] == s[n - 1 - i]:
        return i
return -1
```

### Key detail: odd-length strings

When `n` is odd, the middle position compares with itself, so a match **always** exists. A loop that stops before checking the middle position would be incorrect. For `n = 1`, the answer is `0`.

### Correctness

The loop checks candidate indices in increasing order, beginning with `0`, so the first equality produces the smallest valid index among all visited positions. Every index beyond the midpoint is the mirror of an earlier index, and therefore repeats a comparison already made. Consequently, searching through the midpoint considers all distinct mirrored pairs. If the loop finds no equality, no valid index exists and returning `-1` is correct.

### Complexity

- **Time:** `O(n)` in the worst case (at most `ceil(n / 2)` comparisons).
- **Additional space:** `O(1)`.

## Files — flat ZIP structure

All files are in the ZIP **root**, not separate language subdirectories.

| File | Language / purpose | LeetCode entry point |
| --- | --- | --- |
| `solution.c` | C | `int firstMatchingIndex(char* s)` |
| `solution.cpp` | C++ | `Solution::firstMatchingIndex(string s)` |
| `Solution.java` | Java | `Solution.firstMatchingIndex(String s)` |
| `solution.rs` | Rust | `Solution::first_matching_index(s: String)` |
| `test_cases.md` | Sample and boundary cases | — |
| `verify.py` | Automated cross-language verification | `python3 verify.py` |

Copy the contents of the corresponding source file into LeetCode's editor. LeetCode supplies the `Solution` type for Rust, so `solution.rs` intentionally contains only the `impl Solution` block.

## Run tests locally

```bash
python3 verify.py
```

The verification script uses `gcc`, `g++`, `javac`/`java`, and/or `rustc`, as available. It compiles temporary drivers, compares each result with a separate Python reference implementation, and includes exhaustive and randomized inputs. Compiled test artifacts are created in a temporary directory, not the repository.

**Repository:** https://github.com/fuhrdan/LeetCode
