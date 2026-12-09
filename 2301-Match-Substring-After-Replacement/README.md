# LeetCode 2301 — Match Substring After Replacement

**Difficulty:** Hard  
**Problem:** https://leetcode.com/problems/match-substring-after-replacement/

## Problem

Given strings `s` and `sub`, and directed character replacements `mappings`, determine whether **one contiguous substring of `s`** can match `sub` after changing zero or more characters of `sub`. Each character *position* in `sub` can be replaced **at most once**.

The input alphabet consists of uppercase letters, lowercase letters, and digits. Mappings work **only in the supplied direction**.

### Examples

| `s` | `sub` | `mappings` | Result |
| --- | --- | --- | --- |
| `"fool3e7bar"` | `"leet"` | `[['e','3'],['t','7'],['t','8']]` | `true` |
| `"fooleetbar"` | `"f00l"` | `[['o','0']]` | `false` |
| `"Fool33tbaR"` | `"leetd"` | `[['e','3'],['t','7'],['t','8'],['d','b'],['p','b']]` | `true` |

**Constraints:** `1 <= sub.length <= s.length <= 5000`; `0 <= mappings.length <= 1000`.

## Approach: direct substitution table + window matching

A character `sub[j]` can match `s[start + j]` when either:

1. The two characters are already equal (no replacement); or
2. There is an **explicit** mapping from `sub[j]` to `s[start + j]`.

Build a lookup table `allowed[from][to]` indexed by ASCII character codes. Then examine each starting position `start` for a substring of length `sub.length`. For each position `j`, check those two conditions. If **every** position works, return `true`; otherwise continue to the next start. Return `false` if none match.

```text
allowed = all false
for (old, new) in mappings:
    allowed[old][new] = true

for start = 0 to len(s) - len(sub):
    matches = true
    for j = 0 to len(sub) - 1:
        if sub[j] != s[start+j] and not allowed[sub[j]][s[start+j]]:
            matches = false
            break
    if matches:
        return true
return false
```

### Important details

- **Do not make mappings symmetric.** A mapping `('o', '0')` does not allow `'0'` to become `'o'`.
- **Do not compute a transitive closure.** Mappings `('a','b')` and `('b','c')` do **not** allow `'a'` to become `'c'`: each position may change only once.
- **Do not ignore letter case.** `'a'` and `'A'` are different.
- A mapping can be used on many *different* positions because there is no global limit on how many times a mapping may be used.
- An unchanged character is always valid, even without a mapping.

## Correctness proof

For any fixed window of `s` beginning at `start`, consider a position `j` in `sub`.

- **Necessity:** If the two characters differ, then matching this position requires changing `sub[j]` to `s[start+j]` exactly once. Therefore the mapping from the original character to the target character must explicitly exist. If they are equal, no replacement is needed.
- **Sufficiency:** If the characters are equal, keep `sub[j]` unchanged. Otherwise, use the explicit mapping validated by the lookup table. Each operation affects only that position, so all such choices can be made independently.

Thus, the window can be obtained if and only if every position passes the check. The algorithm tests every possible window and returns `true` exactly when at least one matches. Therefore its answer is correct.

## Complexity

Let `N = len(s)`, `M = len(sub)`, `R = len(mappings)`, and `A = 128` (ASCII lookup table size).

- **Time:** `O(R + (N - M + 1) * M)` in the worst case; `O(N * M + R)` simplified.
- **Auxiliary space:** `O(A^2)` for the fixed character lookup table, which is **O(1)** under the problem's fixed alphabet.

The simple deterministic algorithm easily handles `N <= 5000` without rolling hashes or collision risk.

## Files — flat ZIP root

| File | Language / role | LeetCode entry point |
| --- | --- | --- |
| `solution.c` | C | `bool matchReplacement(char* s, char* sub, char** mappings, int mappingsSize, int* mappingsColSize)` |
| `solution.cpp` | C++ | `Solution::matchReplacement(string s, string sub, vector<vector<char>>& mappings)` |
| `Solution.java` | Java | `Solution.matchReplacement(String s, String sub, char[][] mappings)` |
| `solution.rs` | Rust | `Solution::match_replacement(String, String, Vec<Vec<char>>)` |
| `test_cases.md` | Tests | Documented examples and edge cases |
| `verify.py` | Python 3 | Builds drivers and verifies the source files |

All files are placed directly at the ZIP's top level, **not** in language-specific folders. The source files contain no standalone `main`, as expected by LeetCode. Copy one corresponding solution file into LeetCode's editor to submit it.

## Local testing

From the extracted directory:

```bash
python3 verify.py
```

The script uses `gcc`, `g++`, `javac` / `java`, and `rustc` when installed, builds temporary test drivers, and checks against an independent Python reference implementation. Missing compilers are reported as skipped. Temporary build artifacts are not added to the package.
