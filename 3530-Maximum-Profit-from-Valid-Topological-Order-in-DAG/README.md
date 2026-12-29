# 3530. Maximum Profit from Valid Topological Order in DAG

**Difficulty:** Hard

[LeetCode problem](https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/)

## Problem Description

A directed acyclic graph contains n nodes numbered 0 through n - 1, with a
positive integer score assigned to each node. An edge from u to v requires
u to appear before v.

Choose a valid topological order. A node occupying the 1-based position p
contributes score[node] * p to the total profit. Return the largest possible
profit over all valid orders.

### Example 1

```text
Input: n = 2, edges = [[0,1]], score = [2,3]
Output: 8
```

The only valid order is [0,1], with profit 2 * 1 + 3 * 2 = 8.

### Example 2

```text
Input: n = 3, edges = [[0,1],[0,2]], score = [1,6,3]
Output: 25
```

The optimal order is [0,2,1], with profit 1 * 1 + 3 * 2 + 6 * 3 = 25.

## Constraints

- 1 <= n == score.length <= 22
- 1 <= score[i] <= 100,000
- 0 <= edges.length <= n * (n - 1) / 2
- Each edge is [u,v] with 0 <= u,v < n and u != v.
- The graph is acyclic and contains no duplicate edges.

## Approach: Bitmask Dynamic Programming

A greedy algorithm that selects the smallest available score may fail
because processing a larger-score node can unlock lower-score dependencies.

For example, with score = [10,1,9] and edges = [[0,1]], greedy processing
[2,0,1] produces 32, but [0,1,2] produces 39.

Instead, represent each subset of processed nodes with an n-bit integer.

- prereq[v]: one bit for each immediate prerequisite of node v.
- dp[mask]: greatest profit from a valid prefix containing exactly the nodes
  represented in mask, or zero for unreachable states.
- dp[0] = 0. Because scores are strictly positive, a reachable nonempty
  prefix always has positive profit, so zero safely marks unreachable states.

For each reachable mask, compute pos = popcount(mask) + 1. For every node
v whose bit is unset, check that (mask & prereq[v]) == prereq[v]. If the
condition holds, the node can be appended to the prefix.

```text
next = mask | (1 << v)
dp[next] = max(dp[next], dp[mask] + score[v] * pos)
```

Iterate masks in increasing numerical order: adding an unset bit always
produces a larger mask. The answer is dp[(1 << n) - 1].

To avoid checking already-processed nodes, iterate set bits in the complement
of mask restricted to n bits. C and C++ use GCC/Clang bit operations
(__builtin_popcount and __builtin_ctz); Java and Rust use standard bit methods.

## Correctness

The empty prefix is valid and contributes zero. Assume dp[mask] stores the
maximum profit among valid prefixes using exactly the nodes in mask.

Appending v is legal precisely when v has not yet been processed and all
of its incoming neighbors are already in mask. Every such append contributes
score[v] * (popcount(mask) + 1), regardless of the previous order of mask.

Thus, replacing any lower-profit prefix for mask with its highest-profit
prefix cannot decrease the profit of any future valid completion. The
transition considers every valid next node and retains the maximum profit
for its resulting subset.

Conversely, every nonempty valid prefix can be obtained by removing its
last node from that prefix and then appending it to the remaining subset.
By induction, the transitions compute the optimum for every reachable
subset, including the full set. As the graph is a DAG, the full set is
reachable, so the returned value is the maximum valid profit.

## Complexity

Let m denote the number of edges.

- Time: O(m + n * 2^n)
- Auxiliary space: O(2^n + n)
- At n = 22, the DP holds 4,194,304 32-bit integers (16 MiB).
- Maximum possible profit: 100,000 * (22 * 23 / 2) = 25,300,000,
  within the range of a signed 32-bit integer.

No input mutation or recursion is required.

## Implementations

| Language | File |
|----------|------|
| C | [3530.c](3530.c) |
| C++ | [3530.cpp](3530.cpp) |
| Java | [3530.java](3530.java) |
| Rust | [3530.rs](3530.rs) |

Topics: Array, Graph Theory, Topological Sort, Bitmask DP, Bit Manipulation.
