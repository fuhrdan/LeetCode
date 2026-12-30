# 2053. Kth Distinct String in an Array

**Difficulty:** Easy

[LeetCode problem](https://leetcode.com/problems/kth-distinct-string-in-an-array/)

## Problem Description

Given a list of lowercase strings and a positive integer k, find the kth
string that occurs exactly once in the entire list. Count unique-occurrence
strings in the input's original order. If fewer than k qualify, return an
empty string.

### Examples

```text
Input: arr = ["d","b","c","b","c","a"], k = 2
Output: "a"
```

Only "d" and "a" occur once; "a" is second in input order.

```text
Input: arr = ["aaa","aa","a"], k = 1
Output: "aaa"
```

Every string occurs once, and "aaa" appears first.

```text
Input: arr = ["a","b","a"], k = 3
Output: ""
```

There is only one qualifying string, so the third does not exist.

## Constraints

- 1 <= k <= arr.length <= 1,000
- 1 <= arr[i].length <= 5
- Every string consists of lowercase English letters.

## Approach: Frequency Counting

1. Build a frequency map for all strings.
2. Iterate over the original input, rather than the map's iteration order.
3. For a string whose total frequency is exactly one, decrement k.
4. When k reaches zero, return the current string.
5. Return an empty string if the loop ends first.

C++ uses an unordered_map; Java uses a HashMap; Rust uses a HashMap
with borrowed string keys.

### C implementation

The bounded word length allows a string to be represented by a unique
base-27 number, using digits 1 through 26 for letters a through z.

Because no leading digit is zero, distinct strings cannot have equal
encodings, even if their lengths differ. A five-letter string has an encoded
value at most 27^5 - 1 = 14,348,906, easily fitting in a uint32_t.

A 2,048-slot open-addressed hash table stores counts indexed by the encoded
key. The multiplicative hash chooses a starting slot, and linear probing
resolves bucket collisions by checking the full encoded key. Key zero
marks an unused slot and cannot represent any valid input string.

With at most 1,000 different keys, the table's load factor stays below
0.49 and there is always an unused slot. The implementation allocates a
copy of the answer (including an empty answer) so the caller can free it.

## Correctness

After the first pass, each frequency equals the number of occurrences
of its corresponding string. Consequently, the second pass recognizes
a string as eligible if and only if its frequency is one.

The second pass scans the original order and decrements k exactly once
for each eligible string. Reaching zero therefore identifies the kth
eligible string. If it never reaches zero, fewer than k strings qualify
and the empty result is correct.

## Complexity

Let n be the number of strings, d the number of different strings,
and L the maximum string length.

- Expected time: O(n * L), with hash-table lookups expected constant time
  after computing the key. Since L <= 5, this is O(n).
- Worst-case time for ordinary hash-table implementations can degrade
  under hash collisions (up to O(n^2 * L) for linear probing).
- Auxiliary space: O(d * L) for maps holding copies of string keys, or
  O(d) for borrowed keys. With bounded L this is O(n).
- The C version uses a fixed 2,048-slot table sized for the input cap,
  giving O(1) auxiliary space under the stated fixed constraints.

## Implementations

| Language | File |
|----------|------|
| C | [2053.c](2053.c) |
| C++ | [2053.cpp](2053.cpp) |
| Java | [2053.java](2053.java) |
| Rust | [2053.rs](2053.rs) |

Topics: Array, Hash Table, String, Counting.
