# 3545. Minimum Deletions for At Most K Distinct Characters

**Difficulty:** Easy  
**Topics:** String, Hash Table, Counting, Greedy  
**Problem:** [LeetCode 3545](https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/)

## Problem description

Given a lowercase English string s and a positive integer k, delete as
few characters as possible so that the resulting string contains at most k
distinct letters. Return the minimum number of deletions.

## Examples

| s | k | Output |
| --- | ---: | ---: |
| `"abc"` | 2 | 1 |
| `"aabb"` | 2 | 0 |
| `"yyyzz"` | 1 | 2 |
| `"aaaa"` | 1 | 0 |
| `"aaabbbcc"` | 1 | 5 |
| `"abcdefghijklmnop"` | 1 | 15 |

For yyyzz with k=1, deleting both occurrences of z is cheaper than
deleting all three occurrences of y.

## Constraints

- `1 <= s.length <= 16`
- `1 <= k <= 16`
- s consists only of lowercase English letters.

## Approach: Greedy frequency buckets

1. Count occurrences of each of the 26 possible letters and count how
   many letters have a nonzero frequency.
2. Build a histogram: buckets[f] is the number of distinct letters
   that appear exactly f times. Because the string has at most
   16 characters, frequencies range from 1 to 16.
3. If there are already at most k distinct letters, no deletions are
   needed.
4. Otherwise, process frequencies from smallest to largest. At each
   frequency f, remove as many complete letter groups as needed,
   limited by buckets[f].
5. Add f deletions for each removed group and decrease the distinct
   count until it is at most k.

This avoids sorting and never modifies the input string.

## Correctness

Let d be the initial number of distinct letters. If d <= k, doing
nothing is optimal. Otherwise, at least d-k distinct letters must
disappear completely. A partial deletion of a letter does not reduce
the distinct count, so partial deletions cannot improve the optimum.

Every removed letter costs exactly its frequency. If a proposed
solution removes a letter with higher frequency while keeping a
letter with lower frequency, exchanging those two choices never
increases the number of deletions and preserves the number of
distinct surviving letters.

Repeating this exchange establishes that deleting the d-k
least frequent letter groups is optimal. The frequency histogram
processes those groups in precisely that order.

## Complexity

Let n be the string length.

- **Time:** O(n + 26 + 16) = O(n), using the fixed alphabet and
  maximum frequency in the constraints.
- **Auxiliary space:** O(1): 26 frequency counters and 17 buckets.
- **Input mutation:** None.
- **Sorting:** None.

The C++ implementation uses the standard by-value string parameter;
a caller-side copy, if made, costs O(n) space.

## Implementations

| Language | Source |
| --- | --- |
| C | [3545.c](3545.c) |
| C++ | [3545.cpp](3545.cpp) |
| Java | [3545.java](3545.java) |
| Rust | [3545.rs](3545.rs) |

All implementations use the expected LeetCode submission signatures.
LeetCode supplies the Solution type for Rust.
