# 672. Bulb Switcher II

**Difficulty:** Medium  
**Topics:** Math, Bit Manipulation  
**Problem:** [LeetCode 672](https://leetcode.com/problems/bulb-switcher-ii/)

## Problem description

A room contains n bulbs, initially on. Four buttons toggle respectively
all bulbs, even-numbered bulbs, odd-numbered bulbs, and bulbs with
positions congruent to 1 modulo 3. After exactly presses button
presses, return the number of different reachable bulb configurations.
The same button may be pressed repeatedly.

## Examples

| n | presses | Output |
| ---: | ---: | ---: |
| 1 | 1 | 2 |
| 2 | 1 | 3 |
| 3 | 1 | 4 |
| 3 | 2 | 7 |
| 3 | 3 | 8 |
| 1000 | 0 | 1 |
| 1000 | 1000 | 8 |

## Constraints

- `1 <= n <= 1000`
- `0 <= presses <= 1000`

## Approach: Button parity and a closed-form case analysis

Flipping a bulb twice restores its previous state. Consequently, only
the parity (odd or even) of the number of presses of each button
matters. The buttons also commute, so their order does not matter.

Represent a button by its bit mask of flipped bulbs. The combined
effect is the XOR of the masks for buttons pressed an odd number of
times.

A parity subset of h buttons is attainable in exactly p presses if
and only if h <= p and p-h is even: press each selected button once,
then use pairs of identical button presses to fill any remaining count.

### Why three bulbs are sufficient

Let E, O and T denote the masks for even bulbs, odd bulbs, and bulbs
whose positions are 1 modulo 3. The all-bulbs button is E XOR O.

For the first three bulbs, from left to right:

| Button | Flip mask |
| --- | --- |
| All | 111 |
| Even (E) | 010 |
| Odd (O) | 101 |
| 1 modulo 3 (T) | 100 |

The three masks E, O and T are linearly independent under XOR: examining
bulbs 2 and 3 fixes the coefficients of E and O, and bulb 1 then fixes
the coefficient of T. Therefore the first three bulbs distinguish all
eight combinations of E, O and T. The rest of the bulbs are already
determined by the same three coefficients, so larger n cannot introduce
additional configurations.

### Exactly p presses, for n >= 3

- p = 0: only the initial configuration.
- p = 1: all four button masks are distinct, giving four configurations.
- p = 2: the empty parity subset or any of the six distinct two-button
  subsets, giving seven configurations.
- p = 3: the four one-button subsets and four three-button subsets
  give eight configurations.
- p = 4: all eight even-cardinality subsets are attainable and give
  eight different configurations.

To see why these counts have no collisions, the only nonempty subset
of the four buttons with zero XOR is {All, Even, Odd}. It has three
members, so two different parity subsets of the same cardinality parity
cannot have equal effects. For any p >= 3, every parity subset of the
appropriate parity is achievable (either at most 3 odd-cardinality
buttons or at most 4 even-cardinality buttons), giving all eight states.

### Small n

For n = 1, the even button does nothing, so at any positive press
count both on and off can be reached.

For n = 2, one press yields three distinct nonzero flip masks: 11,
01 and 10. At two presses, the empty subset and combinations of two
different masks give all four states. At three presses, all three
nonzero masks are reachable by pressing one button plus a canceling
pair, and the zero mask by pressing the all, even and odd buttons
once each. Larger press counts preserve these possibilities by
padding with pairs of identical presses.

### Complete decision table

| n | 0 presses | 1 press | 2 presses | 3 or more presses |
| --- | ---: | ---: | ---: | ---: |
| 1 | 1 | 2 | 2 | 2 |
| 2 | 1 | 3 | 4 | 4 |
| >= 3 | 1 | 4 | 7 | 8 |

The implementations return the appropriate entry using constant-time
conditional logic.

## Complexity

- **Time:** O(1), a fixed number of comparisons.
- **Auxiliary space:** O(1), no arrays, recursion or state enumeration
  is necessary in the submission.

## Implementations

| Language | Source |
| --- | --- |
| C | [672.c](672.c) |
| C++ | [672.cpp](672.cpp) |
| Java | [672.java](672.java) |
| Rust | [672.rs](672.rs) |

All implementations use the expected LeetCode submission signatures.
LeetCode supplies the Solution type for Rust.
