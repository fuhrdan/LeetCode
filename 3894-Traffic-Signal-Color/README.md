# 3894. Traffic Signal Color

**Difficulty:** Easy

[LeetCode problem](https://leetcode.com/problems/traffic-signal-color/)

## Problem Description

Given an integer `timer` representing the remaining seconds on a traffic
signal, return its color according to the following mapping:

| Timer | Result |
|------:|--------|
| 0 | Green |
| 30 | Orange |
| 31 through 90, inclusive | Red |
| Any other value | Invalid |

### Example 1

```text
Input: timer = 60
Output: "Red"
```

The value 60 lies in the inclusive interval from 31 through 90.

### Example 2

```text
Input: timer = 5
Output: "Invalid"
```

The value 5 belongs to none of the valid color categories.

## Constraints

- 0 <= timer <= 1000

## Approach

Classify the input directly using conditional checks, or a range pattern in
Rust. Check the special values 0 and 30, then the inclusive interval
31 through 90. Return "Invalid" for any remaining value.

No iteration or auxiliary data structure is necessary.

### Correctness

The conditions for Green, Orange, and Red are mutually exclusive.
Each branch returns the color defined for exactly its allowed inputs.
The fallback covers every input outside those three categories.
Therefore the function returns the required string for every valid input.

## Complexity

- Time: O(1), because the classification uses a fixed number of comparisons.
- Space: O(1), because each possible output has a fixed maximum length of
  seven characters.

The C implementation returns a heap-allocated, null-terminated result that
the caller may free.

## Implementations

| Language | File |
|----------|------|
| C | [3894.c](3894.c) |
| C++ | [3894.cpp](3894.cpp) |
| Java | [3894.java](3894.java) |
| Rust | [3894.rs](3894.rs) |

Topics: Math, String, Simulation, Conditional Logic.
