# 1844. Replace All Digits with Characters

**Difficulty:** Easy  
**LeetCode:** https://leetcode.com/problems/replace-all-digits-with-characters/  
**Languages:** C, C++, Java, Rust

## Problem

You are given a string `s` with lowercase English letters at even (0-based)
indices and digits at odd indices. Replace every digit at an odd index `i`
by the character obtained by shifting `s[i - 1]` forward by the digit's value.
The shifted character is guaranteed not to go beyond `'z'`.

For example, shifting `'a'` by `5` gives `'f'` and shifting `'x'` by `0` gives `'x'`.

Return the transformed string.

### Examples

| Input | Output | Explanation |
|---|---|---|
| `"a1c1e1"` | `"abcdef"` | `a+1=b`, `c+1=d`, `e+1=f` |
| `"a1b2c3d4e"` | `"abbdcfdhe"` | Each odd-position digit is shifted from the preceding letter. |
| `"z0"` | `"zz"` | A zero shift leaves the letter unchanged. |
| `"a"` | `"a"` | No odd-indexed characters to replace. |

### Constraints

- `1 <= s.length <= 100`
- Characters at even indices are lowercase letters; characters at odd indices are digits.
- Every requested shift yields a lowercase letter no later than `'z'`.

## Solution: a single left-to-right pass

The even positions contain the original letters. At each odd index `i`,
the previous character `s[i-1]` is a lowercase letter and `s[i]` is an ASCII digit.
The replacement is computed as:

```text
s[i] = char(s[i - 1] + (s[i] - '0'))
```

Process indices `1, 3, 5, ...` until the end of the string. The algorithm
never modifies an even index, so the preceding letter is always available.

### Walkthrough: `"a1c1e1"`

```text
i = 1: 'a' shifted by 1 -> 'b'  => "abc1e1"
i = 3: 'c' shifted by 1 -> 'd'  => "abcde1"
i = 5: 'e' shifted by 1 -> 'f'  => "abcdef"
```

### Correctness

Every digit is at an odd index, so the loop visits each digit exactly once.
At index `i`, the preceding even-indexed letter was not modified, and the
shift calculation uses exactly the digit originally at `i`. Therefore the
character placed at `i` is the required `shift(s[i-1], s[i])` result. Even
indices are unchanged. After processing all odd indices, the returned
string equals the specified transformation.

## Complexity

- **Time:** `O(n)` for all four implementations, where `n = s.length`.
- **Auxiliary space:** C uses `O(1)` additional space and modifies the
  mutable input string. C++ accepts and returns `std::string` by value (`O(n)`
  storage for its input copy); Java creates a `char[]` (`O(n)` extra space);
  Rust transforms an owned byte vector (`O(n)` storage for the result).

## Files (flat folder, no language subfolders)

| File | Language | LeetCode entry point |
|---|---|---|
| `solution.c` | C | `char* replaceDigits(char* s)` |
| `solution.cpp` | C++ | `Solution::replaceDigits(string s)` |
| `Solution.java` | Java | `Solution.replaceDigits(String s)` |
| `solution.rs` | Rust | `Solution::replace_digits(s: String)` |
| `test_cases.md` | — | Test cases and edge conditions |
| `verify.py` | Python 3 | Local compilation and regression testing |

The C implementation edits its argument; LeetCode supplies writable storage
for this signature. The C++/Java/Rust implementations return a transformed string.
Copy **only the language's source file** into the corresponding LeetCode editor.
LeetCode supplies the runner and, for Rust, the `Solution` type.

## Running the tests

From the extracted ZIP directory:

```bash
python3 verify.py
```

The script uses only the Python standard library and compiles available
toolchains (`gcc`, `g++`, `javac`+`java`, `rustc`) in a temporary directory.
Missing toolchains are reported as **skipped** rather than as passing.
It compares every implementation against an independent Python reference
over examples, edge cases, all valid two-character strings, and reproducible
randomized inputs. No build artifacts are placed in the repository.
