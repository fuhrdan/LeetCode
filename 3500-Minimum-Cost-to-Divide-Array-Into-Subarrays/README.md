# 3500. Minimum Cost to Divide Array Into Subarrays

**Difficulty:** Hard  
**Topics:** Array, Dynamic Programming, Prefix Sum  
**Problem:** [LeetCode 3500](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/)

## Problem description

Given equal-length integer arrays `nums` and `cost`, and a positive integer
`k`, partition the arrays into corresponding contiguous, nonempty segments.
For the t-th segment, covering inclusive indices l through r, the cost is

```text
(sum(nums[0..r]) + k * t) * sum(cost[l..r])
```

where t starts at 1. Return the minimum sum of the segment costs.

## Examples

| nums | cost | k | Output |
| --- | --- | ---: | ---: |
| `[3,1,4]` | `[4,6,6]` | 1 | 110 |
| `[4,8,5,1,14,2,2,12,1]` | `[7,2,8,4,2,2,1,1,2]` | 7 | 985 |
| `[1]` | `[1]` | 1 | 2 |

For the first example, splitting after index 1 yields costs 50 and 60.
For the second example, splitting after indices 3 and 6 yields costs 525,
250 and 210.

## Constraints

- `1 <= nums.length <= 1000`
- `cost.length == nums.length`
- `1 <= nums[i], cost[i], k <= 1000`

## Approach: Prefix sums and one-dimensional dynamic programming

Use exclusive prefix sums:

```text
P[i] = nums[0] + ... + nums[i-1]
C[i] = cost[0] + ... + cost[i-1]
P[0] = C[0] = 0
```

A segment covering the half-open interval [j, i) has an ordinary cost
`P[i] * (C[i] - C[j])` plus its position-dependent penalty.

### Redistribute the penalty

If the segments have boundaries b[0] = 0, b[1], ..., b[m] = n, the
total position-dependent penalty is

```text
sum(t=1..m) k*t*(C[b[t]] - C[b[t-1]])
  = sum(s=0..m-1) k*(C[n] - C[b[s]])
```

Each segment's cost sum is counted once for every segment start up to
and including its own start. We can therefore charge a penalty of
`k * (C[n] - C[j])` whenever a segment starts at j. This removes the
need to track the segment number as a second DP dimension.

### Recurrence

Let dp[i] be the minimum redistributed cost of partitioning the first i
elements, where each segment start is charged using the full array's
cost suffix C[n] - C[j].

```text
dp[0] = 0
dp[i] = min over 0 <= j < i:
    dp[j] + P[i] * (C[i] - C[j]) + k * (C[n] - C[j])
answer = dp[n]
```

For each i, try every possible j marking the start of the last segment.
The intermediate dp[i] values do not represent the original cost of a
standalone prefix, because they charge penalties for the full array.
At dp[n], the redistributed cost exactly equals the original cost.

### Correctness

The penalty identity holds for every partition. Every partition of
the first i elements has a unique last segment [j, i), and its
redistributed cost is the sum of the preceding partition's cost and
the transition term for that segment. By induction on i, the recurrence
selects a minimum redistributed-cost partition at every state. At i=n,
the identity guarantees that the resulting minimum is also the minimum
under the original cost formula.

### Complexity

- **Time:** O(n^2): exactly n(n+1)/2 transitions (500,500 for n=1000).
- **Auxiliary space:** O(n) for the prefix sums and DP.
- **Input mutation:** None.
- Use signed 64-bit integers for all prefix sums, products and DP values.
  The C implementation uses fixed arrays sized for the given maximum n.

## Implementations

| Language | Source |
| --- | --- |
| C | [3500.c](3500.c) |
| C++ | [3500.cpp](3500.cpp) |
| Java | [3500.java](3500.java) |
| Rust | [3500.rs](3500.rs) |

All sources use LeetCode submission signatures. The Rust solution
assumes LeetCode supplies the Solution type.
