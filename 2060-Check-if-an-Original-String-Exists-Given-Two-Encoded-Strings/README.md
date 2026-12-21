# 2060. Check if an Original String Exists Given Two Encoded Strings

**Difficulty:** Hard  
**Topics:** String, Dynamic Programming, Depth-First Search, Memoization  
**Problem:** [LeetCode 2060](https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/)

## Problem description

An encoded string consists of literal lowercase letters and numbers.
Each number represents the length of an unknown nonempty substring.
Adjacent digits may represent one number or multiple consecutive numbers.

Given two encodings, determine whether at least one original lowercase
string is compatible with both. Return true if one exists, or false otherwise.

## Examples

| s1 | s2 | Output |
| --- | --- | --- |
| `internationalization` | `i18n` | true |
| `l123e` | `44` | true |
| `a5b` | `c5b` | false |
| `123` | `6` | true |
| `abc` | `3` | true |
| `a2` | `2b` | true |
| `a` | `b` | false |

## Constraints

- Each encoded string has length between 1 and 40.
- Characters are lowercase English letters or digits 1 through 9.
- No run of consecutive digits has more than three characters.

## Approach: DFS with memoization

Define a state (i, j, diff), where i and j are the number of encoded
characters consumed from s1 and s2, and diff is the difference in
their consumed decoded lengths (s1 minus s2).

The overlapping decoded prefixes have already been matched consistently.
Unmatched decoded positions on the longer side are all unconstrained
wildcards created by numeric tokens.

Start at (0, 0, 0). For each state:

1. If diff <= 0 and s1 starts with a digit at i, try every nonempty
   numeric prefix of its digit run. A token v advances i and adds v
   to diff.
2. If diff >= 0 and s2 starts with a digit at j, try its numeric
   prefixes. A token v advances j and subtracts v from diff.
3. If diff < 0 and the next character of s1 is a letter, match it with
   one pending wildcard from s2. Advance i and add one to diff.
4. If diff > 0 and the next character of s2 is a letter, match it with
   one pending wildcard from s1. Advance j and subtract one from diff.
5. If diff == 0 and both next characters are equal letters, advance
   both indices.
6. Accept only when both encoded strings are exhausted and diff == 0.

At any digit position, the loop tries every possible length of the next
numeric token. For example, 123 can be decoded as 123, 1+23, 12+3, or
1+2+3. Subsequent recursive calls handle the remaining digits.

### Why the difference fits in [-999, 999]

The largest numeric token is 999. Numbers are read only from the side
whose decoded prefix is shorter or equal in length. A numeric token can
therefore bring the difference closer to zero or cross zero by at most
999. Literal-to-wildcard matching always moves the difference toward zero.
Starting at zero, no transition can leave [-999, 999].

The memo table stores 1,999 possible differences per (i, j) pair.
An offset of 999 converts signed differences into nonnegative indices.

### Correctness

Consider choosing a fixed valid tokenization of both encodings. Every
numeric token represents an unconstrained block of the specified length.
Always processing a token from the side with the shorter decoded prefix
is sufficient: the longer side has only unmatched wildcards, while its
already-overlapping characters have been checked.

At equal decoded lengths, equal literal characters are compatible, but
different literal characters cannot match. If either side begins with
a numeric token, the search can consume it and then use its wildcard
positions to match the other side. When the decoded lengths differ,
the shorter side can consume a number or match its next literal to
a pending wildcard. All such valid transitions preserve the invariant.

Every valid tokenization is explored because all numeric prefixes are
considered. Every accepting path has equal final decoded lengths and
no incompatible overlapping literals, so assigning letters to its
wildcards gives a common original string. Conversely, for any common
original string, following its tokenizations and advancing the shorter
side leads to an accepting state.

Every recursive transition increases i or j (or both), so cycles are
impossible. Marking a state visited before exploring it is safe: any
successful search terminates immediately, and a subsequent visit to
an already explored state cannot produce a new result.

## Complexity

Let n and m be the encoded string lengths and D = 1999 be the number
of possible unmatched-length differences.

- **Time:** O(n * m * D); each state has a constant number of transitions
  because a digit run is at most three characters long. Initialization
  also takes O(n * m * D).
- **Auxiliary space:** O(n * m * D) for the visited table and O(n + m)
  for the recursion stack.
- **Input mutation:** None.
- The maximum table contains 41 * 41 * 1999 = 3,360,319 entries.

## Implementations

| Language | Source |
| --- | --- |
| C | [2060.c](2060.c) |
| C++ | [2060.cpp](2060.cpp) |
| Java | [2060.java](2060.java) |
| Rust | [2060.rs](2060.rs) |

All sources use the LeetCode submission signatures. Rust assumes LeetCode
supplies the Solution type.
