# 2262. Total Appeal of A String

**Difficulty:** Hard  
**Topics:** String, Hash Table, Dynamic Programming  
**Problem:** [LeetCode 2262](https://leetcode.com/problems/total-appeal-of-a-string/)

## Problem description

The appeal of a string is the number of distinct letters it contains.
Given a lowercase English string s, return the sum of the appeals of
all its nonempty contiguous substrings. Substrings at different
positions count separately even if they have identical contents.

## Examples

| Input | Output |
| --- | ---: |
| `"abbca"` | 28 |
| `"code"` | 20 |
| `"a"` | 1 |
| `"aaaa"` | 10 |
| `"abc"` | 10 |

## Constraints

- `1 <= s.length <= 100000`
- s consists of lowercase English letters.

## Approach: Last-occurrence dynamic programming

Use a 26-element array last, initially all zeros, to store the last
one-based position at which each letter appeared. Zero means that the
letter has not been seen yet.

Maintain two 64-bit accumulators:

- ending: sum of the appeals of all substrings ending at the current
  position.
- total: sum of ending over all positions processed so far.

For each character c at one-based position p:

```text
ending += p - last[c]
total += ending
last[c] = p
```

Return total after the final character.

### Example: abbca

| p | Character | Previous position | Added appeal | ending | total |
| ---: | :---: | ---: | ---: | ---: | ---: |
| 1 | a | 0 | 1 | 1 | 1 |
| 2 | b | 0 | 2 | 3 | 4 |
| 3 | b | 2 | 1 | 4 | 8 |
| 4 | c | 0 | 4 | 8 | 16 |
| 5 | a | 1 | 4 | 12 | 28 |

## Correctness

Suppose p is the current one-based position and q is the previous
position of the current letter c, or zero if it has not appeared.

All substrings ending at p-1 can be extended to position p, and
the new singleton at p is also a substring ending there.

A substring starting at a position at most q already contained c,
so appending c does not change its distinct-character count.
For each starting position from q+1 through p, the new substring
ending at p gains one distinct character (or is the new singleton
with appeal one). Thus exactly p-q new contributions of one are
added to ending.

By induction, ending equals the sum of the appeals of every substring
ending at p. Every nonempty substring has exactly one ending position,
so accumulating ending for all p counts every substring exactly once.
The returned total is therefore the required sum.

## Complexity

Let n be the string length.

- **Time:** O(n), one constant-work iteration per character.
- **Auxiliary space:** O(1), 26 last-occurrence entries and two
  64-bit accumulators.
- **Input mutation:** None.
- **Overflow:** Use signed 64-bit arithmetic. The answer is bounded
  above by 26*n*(n+1)/2, which fits in a signed 64-bit integer for
  n <= 100000 but can exceed the 32-bit integer limit.

C++ uses the standard by-value string parameter; a caller-side copy,
if made, additionally requires O(n) space.

## Implementations

| Language | Source |
| --- | --- |
| C | [2262.c](2262.c) |
| C++ | [2262.cpp](2262.cpp) |
| Java | [2262.java](2262.java) |
| Rust | [2262.rs](2262.rs) |

All implementations use the expected LeetCode submission signatures.
LeetCode supplies the Solution type for Rust.
