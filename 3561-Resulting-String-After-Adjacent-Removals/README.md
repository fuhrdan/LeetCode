# LeetCode 3561 — Resulting String After Adjacent Removals

**Difficulty:** Medium  
**Problem:** [3561. Resulting String After Adjacent Removals](https://leetcode.com/problems/resulting-string-after-adjacent-removals/)

## Problem

Given a string `s` containing lowercase English letters, repeatedly remove the **leftmost** adjacent pair whose letters are consecutive in the circular alphabet (`a` follows `z`). Stop when no removable pair remains and return the final string.

A pair qualifies when the absolute difference between its character codes is **1** or **25**.

### Examples

| Input | Output | Why |
| --- | --- | --- |
| `"abc"` | `"c"` | Remove the leftmost `"ab"`. |
| `"adcb"` | `""` | Remove `"dc"`, then `"ab"`. |
| `"zadb"` | `"db"` | Remove the circular pair `"za"`. |

**Constraints:** `1 <= s.length <= 100000`; `s` consists only of `a` through `z`.

## Approach: stack simulation

Scanning the string left to right, maintain a stack representing the fully reduced prefix:

1. If the stack is nonempty and its last character is consecutive to the current character in either direction, **pop** that last character. The current character is removed too.
2. Otherwise, **push** the current character.
3. The remaining stack is the answer.

The alphabet wraps around: both `"az"` and `"za"` can be removed.

### Walkthrough: `"adcb"`

| Read | Stack afterward | Action |
| --- | --- | --- |
| `a` | `a` | Push |
| `d` | `ad` | Push |
| `c` | `a` | Remove `dc` |
| `b` | *empty* | Remove `ab` |

**Answer:** `""`.

### Why the stack matches the *leftmost* rule

After consuming each prefix, the stack is that prefix's final result under leftmost removals, and has no removable adjacent pair. When the next character arrives, the **only** newly possible removable pair is between the stack's last character and the new character. If it qualifies, remove both; otherwise append the new character. Thus the stack exactly tracks the specified process. By induction on prefix length, its final content is the required answer.

Importantly, this is **not** a strategy that can arbitrarily choose removable pairs; the stack precisely implements the required leftmost priority.

## Complexity

Let `n = s.length`:

- **Time:** `O(n)`; each character is pushed once and popped at most once.
- **Auxiliary space:** `O(n)` for the result stack.

## LeetCode submission files

All files live in the **same directory** (no language-specific subfolders):

| File | Language | Entry point |
| --- | --- | --- |
| `solution.c` | C | `char* resultingString(char* s)` |
| `solution.cpp` | C++ | `Solution::resultingString(string s)` |
| `Solution.java` | Java | `Solution.resultingString(String s)` |
| `solution.rs` | Rust | `Solution::resulting_string(String)` |
| `verify.py` | Python | Local test runner, not a LeetCode submission |
| `test_cases.md` | Markdown | Verification scenarios and expected answers |

Copy the content of the appropriate source file into the LeetCode editor. The C implementation allocates a new null-terminated result buffer, as is conventional for LeetCode C string-returning methods. Rust relies on the `Solution` type supplied by LeetCode.

## Running tests locally

From this directory:

```bash
python3 verify.py
```

The test script uses the installed C, C++, Java, and Rust compilers when available. Missing compilers are reported as **skipped**, not as successful tests. It compares the implementations against a separate direct **leftmost-removal simulator** for exhaustive and randomized small inputs; large inputs are also checked against a linear reference.

## Related techniques

This is an example of *adjacent pair cancellation with a stack*, similar in structure to [LeetCode 1047 — Remove All Adjacent Duplicates in String](https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/), but with a different cancellation rule and circular alphabet handling.
