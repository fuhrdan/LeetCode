# 1796. Second Largest Digit in a String

**Difficulty:** Easy

[LeetCode problem](https://leetcode.com/problems/second-largest-digit-in-a-string/)

## Problem Description

Given a string containing lowercase English letters and decimal digits,
return the second-largest distinct digit occurring in the string.
If fewer than two different digits occur, return -1.

### Example 1

```text
Input: s = "dfa12321afd"
Output: 2
```

The distinct digits are 1, 2, and 3. The second-largest is 2.

### Example 2

```text
Input: s = "abc1111"
Output: -1
```

Although 1 occurs multiple times, no other digit occurs.

## Constraints

- 1 <= s.length <= 500
- The string contains lowercase English letters and decimal digits only.

## Approach: Track Two Distinct Maximums

1. Initialize largest and secondLargest to -1.
2. Scan the string once, ignoring letters.
3. Convert a digit character to its numeric value by subtracting '0'.
4. If it exceeds largest, move the previous largest to secondLargest
   and store the new digit as largest.
5. Otherwise, if it is strictly smaller than largest but greater than
   secondLargest, replace secondLargest.
6. Return secondLargest.

The strict comparison prevents repeated copies of the largest digit
from being mistaken for a second distinct digit.

### Correctness

After processing each prefix, largest is the greatest digit seen so far
(or -1 if none has appeared), and secondLargest is the greatest digit
strictly below largest (or -1 if none exists).

A new maximum displaces the old maximum, which becomes the second-largest.
A smaller digit replaces the second-largest only when it improves it.
An equal maximum or a non-improving digit leaves the values unchanged.
Ignoring letters maintains the same invariant.

At the end, secondLargest therefore has exactly the required value,
including -1 when no second distinct digit exists.

## Complexity

- Time: O(n), where n is the string length.
- Auxiliary space: O(1).
- One traversal, no sorting and no extra data structures.
- C++ uses LeetCode's by-value string parameter; the algorithm itself
  needs only constant additional working storage.

## Implementations

| Language | File |
|----------|------|
| C | [1796.c](1796.c) |
| C++ | [1796.cpp](1796.cpp) |
| Java | [1796.java](1796.java) |
| Rust | [1796.rs](1796.rs) |

Topics: String, Enumeration.
