# 3842. Toggle Light Bulbs

**Difficulty:** Easy

[LeetCode problem](https://leetcode.com/problems/toggle-light-bulbs/)

## Problem

There are 100 bulbs labeled 1 through 100, all initially off. Given an array
of bulb labels, flip the state of each indicated bulb in the order they appear.
Return the labels that are still on, in increasing order.

### Example 1

```text
Input: bulbs = [10,30,20,10]
Output: [20,30]
```

Bulb 10 is toggled twice and ends off. Bulbs 20 and 30 are toggled once.

### Example 2

```text
Input: bulbs = [100,100]
Output: []
```

Bulb 100 is toggled twice, leaving every bulb off.

## Constraints

- 1 <= bulbs.length <= 100
- 1 <= bulbs[i] <= 100

## Approach: Track parity

For each bulb, only the parity of its number of toggles matters. An even
number leaves it off; an odd number leaves it on.

1. Initialize a state array of 101 entries to zero/false; index zero is unused.
2. For every input label, invert its corresponding state.
3. Scan labels 1 through 100 and append every label whose state is on.

In C, XOR with 1 flips the state: 0 XOR 1 = 1 and 1 XOR 1 = 0.
The other implementations use Boolean negation.

### Correctness

After processing any prefix of the input, each state indicates whether its
bulb has appeared an odd number of times in that prefix. This is true for an
empty prefix because all bulbs start off. Each next occurrence reverses
exactly one state's parity and leaves all other states unchanged.

Consequently, after processing all occurrences, the state array identifies
exactly the bulbs that are on. Traversing labels from 1 to 100 adds each
such bulb once in increasing order, so the result is correct without sorting.

## Complexity

Let n be the length of the input and B = 100 be the number of bulbs.

- Time: O(n + B), or O(n) because B is fixed.
- Auxiliary space: O(B), or O(1) for the fixed-size state array.
- Output: At most min(n, B) labels. The C version allocates capacity for n
  labels; the caller frees the returned array.

## Implementations

| Language | File |
|----------|------|
| C | [3842.c](3842.c) |
| C++ | [3842.cpp](3842.cpp) |
| Java | [3842.java](3842.java) |
| Rust | [3842.rs](3842.rs) |

Topics: Array, Simulation, Bit Manipulation, Sorting (avoided).
