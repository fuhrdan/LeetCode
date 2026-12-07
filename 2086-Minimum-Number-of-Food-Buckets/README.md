# LeetCode 2086 — Minimum Number of Food Buckets to Feed the Hamsters

**Difficulty:** Medium  
**Problem:** https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/

## Problem

Given a street string `hamsters` containing only `H` (hamster) and `.` (empty), place the **fewest food buckets** in empty positions so that every hamster has a bucket in an immediately adjacent cell. A bucket may feed hamsters on **both** sides. Return the minimum bucket count, or `-1` if feeding everyone is impossible.

**Constraints:** `1 <= hamsters.length <= 100000`.

### Examples

| Input | Output | Reason |
| --- | ---: | --- |
| `"H..H"` | `2` | Buckets at indices 1 and 2. |
| `".H.H."` | `1` | One bucket at index 2 feeds both hamsters. |
| `".HHH."` | `-1` | The middle hamster has no empty neighbor. |
| `"."` | `0` | There are no hamsters. |
| `"H"` | `-1` | There is no place for a bucket. |

## Algorithm — Greedy, left to right

Process the street from left to right. For every hamster (`H`):

1. If a bucket (`B`) is already immediately to its left, it is fed; move on.
2. Otherwise, if the cell **to its right** is empty, place a bucket there.
3. Otherwise, if the cell **to its left** is empty, place a bucket there.
4. Otherwise, return `-1`.

Use `B` internally to mark a placed bucket, distinct from the original `H` and `.` characters.

**Important:** Prefer the **right** side when both positions are empty. A right-side bucket feeds the current hamster and might also feed the next hamster at index `i + 2`, whereas a left-side bucket cannot help an unprocessed hamster.

### Pseudocode

```text
buckets = 0
for i from 0 to length - 1:
    if street[i] != 'H': continue
    if i > 0 and street[i-1] == 'B': continue
    if i+1 < length and street[i+1] == '.':
        street[i+1] = 'B'
    else if i > 0 and street[i-1] == '.':
        street[i-1] = 'B'
    else:
        return -1
    buckets += 1
return buckets
```

## Correctness argument

Consider the leftmost hamster not yet fed when it is processed. Any valid solution must place a bucket in one of its two neighboring positions. If its right neighbor is available, choose it: exchanging a left-neighbor bucket for the right-neighbor bucket does not affect previously processed hamsters (they were already fed), and can only improve the chance of feeding a later hamster. If the right neighbor cannot hold a bucket but the left one can, that left position is necessary. If neither position can hold a bucket and no bucket is already on the left, feeding that hamster is impossible.

Thus every greedy bucket placement is consistent with an optimal solution, and each hamster is fed when reached. The algorithm returns the minimum possible number of buckets, or `-1` exactly when no solution exists.

## Complexity

- **Time:** `O(n)` — one pass over the string.
- **Extra space:** `O(1)` if the input can be modified in place (C); `O(n)` for a mutable copy (C++ and Java). Rust takes ownership of its `String` and reuses its byte buffer.

## Files — all at ZIP root

| File | Language | LeetCode method |
| --- | --- | --- |
| `solution.c` | C | `int minimumBuckets(char *hamsters)` |
| `solution.cpp` | C++ | `int Solution::minimumBuckets(string hamsters)` |
| `Solution.java` | Java | `int Solution.minimumBuckets(String hamsters)` |
| `solution.rs` | Rust | `Solution::minimum_buckets(String) -> i32` |
| `test_cases.md` | All | Examples and edge cases |
| `verify.py` | All | Automated compilation and correctness tests |

Copy the relevant source file's contents into LeetCode's editor for that language. All four solutions use the same greedy logic. **Note:** C marks bucket positions in the caller's string; pass a mutable null-terminated character buffer.

## Running tests locally

Requires Python 3.8+ and one or more installed compilers: `gcc`, `g++`, `javac`/`java`, or `rustc`.

```bash
python3 verify.py
```

The test script automatically skips a language when its compiler is unavailable. It checks the three official examples, exhaustive short strings, randomized inputs against an independent dynamic-programming oracle (and a brute-force oracle for short strings), and large stress cases.
