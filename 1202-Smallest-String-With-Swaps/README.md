# LeetCode 1202 — Smallest String With Swaps

[View problem on LeetCode](https://leetcode.com/problems/smallest-string-with-swaps/) · **Medium**

Production-ready, independent solutions in **C, C++, Java, and Rust**. All source files are in the same directory for convenient GitHub publishing and LeetCode submission.

## Problem

Given a lowercase string `s` and a list of zero-indexed pairs of positions, you may swap the characters at either end of any listed pair **as many times as you want**. Return the **lexicographically smallest** string obtainable.

### Examples

| `s` | `pairs` | Result |
|---|---|---|
| `"dcab"` | `[[0,3],[1,2]]` | `"bacd"` |
| `"dcab"` | `[[0,3],[1,2],[0,2]]` | `"abcd"` |
| `"cba"` | `[[0,1],[1,2]]` | `"abc"` |

**Constraints**

- `1 <= s.length <= 100000`
- `0 <= pairs.length <= 100000`
- All pair indices are between `0` and `s.length - 1`.
- `s` contains lowercase English letters only.

## Approach: Union-Find (Disjoint Set Union) + letter frequencies

Think of the string indices as vertices in an undirected graph. Each allowed swap is an edge. Any indices in the same connected component can exchange their characters by following edges, so **all characters inside a connected component may be freely permuted**. Characters cannot cross components.

1. Create a DSU with one component per index.
2. For each pair `[a,b]`, union the components containing `a` and `b`.
3. Count the occurrences of each of the **26** lowercase letters in every component, using the component representative as its key.
4. Scan the string positions from left to right. For the component containing the current position, take its **smallest remaining character** and decrease that character's count.
5. Return the completed string.

All implementations use **path compression** and **union by size**. Letter counts are stored in a fixed 26-slot array per possible component root (or an equivalent flat array), avoiding a need to sort component contents.

### Walkthrough

For `s = "dcab"`, `pairs = [[0,3],[1,2]]`:

- Component `{0,3}` has letters `{d,b}`. In index order, place `b` at `0` and `d` at `3`.
- Component `{1,2}` has letters `{c,a}`. Place `a` at `1` and `c` at `2`.
- The final string is **`"bacd"`**.

Adding pair `[0,2]` connects those two components. Now all four letters can be rearranged, producing **`"abcd"`**.

## Why it is correct

**Lemma 1 — Components identify exactly the mutually permutable positions.** Every permitted swap stays within a connected component. Conversely, swaps along a path allow characters at two vertices of a connected component to be exchanged, so its characters can realize any permutation. Therefore the multiset of characters in each component is fixed, but their positions within that component are unrestricted.

**Lemma 2 — Greedy placement is optimal.** Process indices in increasing order. At each index `i`, its component's smallest remaining character can be placed at `i` by Lemma 1. Choosing a larger character instead would make the entire output lexicographically larger at the earliest such index; later characters cannot compensate for that. Hence this choice is optimal at every position.

**Theorem.** The algorithm preserves each component's character multiset and places its characters in lexicographically minimal index order. By the lemmas, the output is achievable and no achievable string is lexicographically smaller.

## Complexity

Let `n = s.length` and `p = pairs.length`, and let `α(n)` be the inverse Ackermann function.

- **Time:** `O((n + p) α(n) + 26n)` — union/find operations, frequency-array initialization, and at most 26 character checks per output position.
- **Auxiliary space:** `O(26n + n)` = `O(n)` — frequency counts, DSU arrays, and the result.

With `n <= 100000`, a 26-integer-per-index count table occupies approximately 10.4 MB when using 32-bit integers.

## Files (flat ZIP layout)

```text
README.md
solution.c
solution.cpp
Solution.java
solution.rs
test_cases.md
verify.py
```

| File | LeetCode entry point |
|---|---|
| `solution.c` | `char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize)` |
| `solution.cpp` | `string Solution::smallestStringWithSwaps(string s, vector<vector<int>>& pairs)` |
| `Solution.java` | `String Solution.smallestStringWithSwaps(String s, List<List<Integer>> pairs)` |
| `solution.rs` | `Solution::smallest_string_with_swaps(s: String, pairs: Vec<Vec<i32>>) -> String` |

**LeetCode submission:** Copy the contents of **one** language-specific file into that language's LeetCode editor. The source files intentionally omit standalone `main` functions. The C implementation returns a newly allocated null-terminated string; LeetCode's caller owns it.

## Run the automated tests

With Python 3 and one or more installed compilers (`gcc`, `g++`, `javac` + `java`, `rustc`), run:

```bash
python3 verify.py
```

On Windows, `python verify.py` also works. The script compiles the available language implementations, runs the same test suite against each, and compares outputs against an **independent graph flood-fill reference implementation**. It uses a temporary build directory and prints `SKIPPED` for any missing compiler.

The suite includes all three official examples, special cases, exhaustive short strings, randomized connectivity graphs, and maximum-size strings/pair lists. See [test_cases.md](test_cases.md).
