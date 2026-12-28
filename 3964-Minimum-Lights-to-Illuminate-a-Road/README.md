# 3964. Minimum Lights to Illuminate a Road

**Difficulty:** Medium

[LeetCode problem](https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/)

## Problem Description

A road consists of positions 0 through n - 1. The array `lights` describes
which positions have working lamps and their illumination radii.

A positive value v at index i covers the inclusive interval from
max(0, i - v) through min(n - 1, i + v). A zero contributes no illumination.

An additional bulb may be installed at any road position and has a radius
of exactly one position in each direction. Find the smallest number of
additional bulbs needed to illuminate the entire road.

### Example 1

```text
Input: lights = [0,0,0,0]
Output: 2
```

Place bulbs at indices 1 and 3 to cover all four positions.

### Example 2

```text
Input: lights = [0,0,0,2,0]
Output: 1
```

The existing bulb at index 3 covers indices 1 through 4.
One additional bulb at index 1 covers the remaining dark position.

## Constraints

- 1 <= n == lights.length <= 100,000
- 0 <= lights[i] <= n

## Approach: Interval Sweep + Greedy

1. Create an array `ends` of length n, initialized to zero.
2. For every positive lamp radius v at index i, compute the clipped
   half-open interval [left, right), where:
   - left = max(0, i - v)
   - right = min(n, i + v + 1)
   - ends[left] = max(ends[left], right)
3. Sweep indices i from left to right, maintaining `reach`, the furthest
   exclusive endpoint among the existing and newly installed intervals
   that have begun at or before i.
4. Update reach using ends[i]. If i >= reach, position i is dark.
   Install a radius-one lamp centered at min(i + 1, n - 1), increasing
   reach to min(n, i + 3). Increment the answer.
5. Return the count.

The original array is unchanged. Storing the furthest endpoint for
each interval start avoids explicitly marking every illuminated position.

## Correctness

During the sweep, every position strictly to the left of the current
index has already been illuminated. An existing interval that could cover
index i necessarily has a start at or before i, so the maintained reach
correctly identifies whether the current position is illuminated.

If position i is dark, every feasible completion must install a bulb that
covers i. The rightmost allowed center that covers i is min(i + 1, n - 1).
Its interval covers i and extends as far to the right as any new bulb
covering i can. Substituting it for such a bulb in an optimal completion
cannot lose any necessary coverage: positions before i are already covered,
and every position at or after i covered by the replaced bulb remains
covered. Thus choosing this rightmost bulb is consistent with an optimal
completion.

Repeatedly applying the exchange argument yields an optimal solution
covering the entire road.

## Complexity

- Time: O(n), using one pass to build intervals and one to sweep them.
- Auxiliary space: O(n) for the array of maximum endpoints.
- Input mutation: None.

## Implementations

| Language | File |
|----------|------|
| C | [3964.c](3964.c) |
| C++ | [3964.cpp](3964.cpp) |
| Java | [3964.java](3964.java) |
| Rust | [3964.rs](3964.rs) |

Topics: Array, Intervals, Greedy, Sweep Line.
