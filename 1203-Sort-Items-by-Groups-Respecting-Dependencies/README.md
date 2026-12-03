# 1203. Sort Items by Groups Respecting Dependencies

[LeetCode Problem 1203](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/) · **Hard** · Graphs / Topological Sort / Kahn's Algorithm

## Problem summary

You have `n` items, with each item assigned to a group `group[i]` or `-1` if it does not belong to a group. For each item `i`, the list `beforeItems[i]` gives the items that **must come before** `i`.

Return **any ordering** of the items that satisfies both requirements:

1. All items of the same group occur **consecutively**.
2. Every item appears **after** all the items in its `beforeItems` list.

Return an **empty array** if no ordering satisfies both requirements.

### Examples

**Example 1 — an ordering exists**

```text
n = 8
m = 2
group = [-1,-1,1,0,0,1,0,-1]
beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]

One valid result: [6,3,4,1,5,2,0,7]
```

**Example 2 — impossible group ordering**

```text
n = 8
m = 2
group = [-1,-1,1,0,0,1,0,-1]
beforeItems = [[],[6],[5],[6],[3],[],[4],[]]

Result: []
```

The second example creates circular dependencies *between groups*, even though the item dependencies alone may not have a directed cycle.

### Constraints

- `1 <= m <= n <= 30,000`
- `group.length == beforeItems.length == n`
- `-1 <= group[i] < m`
- Every predecessor is a valid item index, distinct from `i`.
- A predecessor does not appear twice in the same `beforeItems[i]` list.

## Solution: two topological sorts

A topological order of **items** respects the dependency relationships, but it does **not** by itself force items from one group to remain together. A topological order of **groups** ensures groups occur in a valid order, but does **not** by itself order the items inside each group.

We therefore construct **both** directed graphs:

1. **Normalize missing groups.** Give each `group[i] == -1` item its *own new group* starting at index `m`. These are singleton groups, so they never create an artificial contiguity constraint between unrelated ungrouped items.
2. **Item graph:** For every `u` in `beforeItems[v]`, add `u -> v` to the item graph.
3. **Group graph:** If `group[u] != group[v]`, also add `group[u] -> group[v]` to the group graph. Dependencies within one group do not create group edges.
4. **Topologically sort both graphs** with Kahn's algorithm (indegree counting plus a queue). If either sort cannot visit every node, return `[]`.
5. **Bucket the items by group, preserving their order from the item topological sort.** Concatenate these buckets following the group topological order.

You do **not** need to deduplicate repeated group edges. Each edge increases indegree once, and Kahn's algorithm decrements it once, so the indegrees remain consistent.

### Pseudocode

```text
for each item i with group[i] == -1:
    group[i] = next_unused_group_id++

for each item v:
    for each predecessor u in beforeItems[v]:
        item_graph.add_edge(u, v)
        if group[u] != group[v]:
            group_graph.add_edge(group[u], group[v])

groups = topological_sort(group_graph)
items  = topological_sort(item_graph)
if either sort failed:
    return []

for item in items:
    bucket[group[item]].append(item)

result = []
for g in groups:
    result.extend(bucket[g])
return result
```

## Why it works

**Every dependency is respected.** For an item dependency `u -> v`, either `u` and `v` share a group or they belong to different groups. If they share a group, their relative order follows the item topological sort and is preserved in that group's bucket. If they differ, the group graph has the edge `group[u] -> group[v]`, so the entire group containing `u` is emitted before the group containing `v`.

**Every group is contiguous.** The algorithm emits each group bucket in a single block. Each originally ungrouped item gets its own group, so this grouping introduces no extra restriction.

**It detects when no solution exists.** Any valid ordering must respect every item dependency and all cross-group dependencies, so neither the item graph nor the group graph can contain a directed cycle. Conversely, when both graphs admit topological sorts, the concatenation above is a valid ordering. Therefore returning `[]` exactly when a topological sort fails is correct.

## Complexity

Let `E = sum(len(beforeItems[i]))` be the number of dependency edges and let `G <= m + n` be the number of groups after assigning singleton groups to ungrouped items.

| Resource | Complexity | Reason |
| --- | --- | --- |
| Time | **O(n + m + E)** | Build both graphs, topologically sort them, and group the items |
| Auxiliary space | **O(n + m + E)** | Two adjacency representations, indegrees, queues, and output buffers |

This solution is iterative (no recursive DFS), so long dependency chains of up to 30,000 items do not cause stack overflow.

## Source files (flat folder)

All source files live **in the archive root**, not in separate language folders.

| File | Language | LeetCode interface |
| --- | --- | --- |
| `solution.c` | C | `int* sortItems(int n, int m, int* group, int groupSize, int** beforeItems, int beforeItemsSize, int* beforeItemsColSize, int* returnSize)` |
| `solution.cpp` | C++17 | `vector<int> Solution::sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems)` |
| `Solution.java` | Java | `int[] Solution.sortItems(int n, int m, int[] group, List<List<Integer>> beforeItems)` |
| `solution.rs` | Rust | `Vec<i32> Solution::sort_items(i32, i32, Vec<i32>, Vec<Vec<i32>>)` |
| `test_cases.md` | Documentation | Example, edge, and stress-test descriptions |
| `verify.py` | Python 3 | Standard-library-only cross-language test runner |

**LeetCode submission:** Open the language tab on LeetCode and paste the contents of the corresponding solution file. Do not paste the test runner. The code uses the platform's expected entry point and does not require a separate `main` function or external libraries.

**C-specific note:** On success, the returned array is dynamically allocated and `*returnSize = n`. On failure the function returns `NULL` with `*returnSize = 0`. The caller (LeetCode) manages the returned memory.

## Running tests locally

From the extracted folder:

```bash
python3 verify.py
```

On Windows, you can use:

```powershell
py verify.py
```

The script detects installed `gcc`, `g++`, `javac`/`java`, and `rustc`, compiles the corresponding solution with a temporary input/output driver, and validates each resulting order. A missing compiler is reported as **SKIPPED**, not **PASSED**.

The test runner checks **1,736 scenarios**, including:

- Both official examples.
- 1,600 small randomized cases checked against an **independent exhaustive state-space search**.
- 120 medium-sized, valid, randomly generated dependency graphs.
- Six stress cases with **30,000 items**, including dependency chains, singleton groups, and a group-level cycle.

For each feasible case, it checks the returned list is a permutation of the item indices, every dependency is respected, and each group's items are contiguous. Because LeetCode accepts **any** valid order, the test runner does not demand one specific ordering.

### Verification in the creation environment

- **C:** 1,736 / 1,736 passed.
- **C++:** 1,736 / 1,736 passed.
- **Java:** 1,736 / 1,736 passed.
- **Rust:** source included, but `rustc` was not available; Rust was **not compiled or executed**.

## Repository placement

You can add this folder to your [LeetCode solutions repository](https://github.com/fuhrdan/LeetCode), or copy all seven files into the directory you use for problem 1203.
