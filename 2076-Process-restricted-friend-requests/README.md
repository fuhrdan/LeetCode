# LeetCode 2076 — Process Restricted Friend Requests

**Difficulty:** Hard  
**Problem:** https://leetcode.com/problems/process-restricted-friend-requests/

## Problem

There are `n` people, labeled `0` through `n - 1`, initially in separate friendship groups. A restriction `[x, y]` means that `x` and `y` may **never be in the same connected friendship group**. Process requests `[u, v]` **in order**, accepting a request if joining their groups would not violate any restriction. Return one Boolean result per request. An already-connected pair is accepted.

**Constraints:** `2 <= n <= 1000`, up to `1000` restrictions and `1000` requests. Each pair contains two distinct person IDs.

### Examples

| `n` | `restrictions` | `requests` | Output |
| --- | --- | --- | --- |
| `3` | `[[0,1]]` | `[[0,2],[2,1]]` | `[true,false]` |
| `3` | `[[0,1]]` | `[[1,2],[0,2]]` | `[true,false]` |
| `5` | `[[0,1],[1,2],[2,3]]` | `[[0,4],[1,2],[3,1],[3,4]]` | `[true,false,true,false]` |

## Approach — Disjoint Set Union (Union-Find)

A **disjoint set union** (DSU) data structure maintains the current connected friendship groups. It supports finding the representative of a person's group and merging groups efficiently. All four implementations use **path compression** and **union by size**.

For each request `[u, v]`:

1. Find `ru = find(u)` and `rv = find(v)`.
2. If `ru == rv`, accept the request: these people are already connected.
3. Otherwise, inspect **every original restriction** `[x, y]`. Reject the request if `find(x) == ru && find(y) == rv`, or the same check with the groups reversed. Such a restriction would be violated by the proposed merge.
4. If no restriction conflicts, **merge** the two groups and accept the request. If any restriction conflicts, leave DSU unchanged and reject it.

Restrictions never change; checking their endpoints' **current DSU representatives** automatically accounts for indirect friendships.

### Why this is correct

Initially everyone is alone, so no restriction has both endpoints in one group. Assume the DSU correctly captures all accepted friendships and none violate restrictions before a request.

- **Already connected:** accepting the request does not change any group, so it is safe.
- **Different groups:** a proposed merge can introduce a new violation only when the restriction's endpoints lie on opposite sides of those **two** groups. The algorithm checks precisely those restrictions. If any exists it rejects without altering DSU; otherwise the union is safe.

By induction, each decision is correct and the DSU represents exactly the accepted requests.

### Complexity

Let `N = n`, `R = restrictions.length`, and `Q = requests.length`. DSU operations take amortized `O(α(N))` time, where `α` is the inverse Ackermann function.

- **Time:** `O(N + Q · (R + 1) · α(N))`, at most about a million restriction checks under the given limits.
- **Auxiliary space:** `O(N + Q)` including the returned Boolean array; `O(N)` excluding output.

This intentionally simple solution is fast enough for all stated constraints. Unlike solutions that maintain extra component-conflict sets, it is straightforward to audit and does not risk stale restriction data after unions.

## Contents — all files at the ZIP root

| File | Language / purpose |
| --- | --- |
| `solution.c` | C (`bool* friendRequests(...)`) |
| `solution.cpp` | C++ (`Solution::friendRequests`) |
| `Solution.java` | Java (`Solution.friendRequests`) |
| `solution.rs` | Rust (`Solution::friend_requests`) |
| `test_cases.md` | Examples, edge cases, and stress-test descriptions |
| `verify.py` | Cross-language test runner with an independent Python oracle |
| `README.md` | This GitHub-ready explanation |

### Submit to LeetCode

Copy the contents of **one** solution file into the matching language's LeetCode editor. The source files intentionally do not define a `main` method. The C function returns a heap-allocated Boolean array and writes its length to `returnSize`, as required by LeetCode.

### Run locally

Python 3 is required. The script detects whichever of `gcc`, `g++`, `javac`/`java`, or `rustc` are installed and skips unavailable languages:

```bash
python3 verify.py
```

The test harness uses a separate graph-traversal oracle, reproducible random cases, and maximum-constraint stress cases. All generated temporary executables/classes live in a temporary directory, not beside the submission files.

### Repository note

**All files are in the main directory of this ZIP** with no language subfolders. The folder can be added to a repository such as `LeetCode/2076-Process-Restricted-Friend-Requests/`.
