# LeetCode 2295 — Replace Elements in an Array

**Difficulty:** Medium  
**Problem:** https://leetcode.com/problems/replace-elements-in-an-array/

## Problem

You are given an array `nums` containing **distinct positive integers** and a list of operations `[old, new]`.
Process each operation in order, replacing the currently existing `old` value with `new`, which is guaranteed **not to be present** when the operation begins. Return the resulting array with its original position order preserved.

### Examples

**Example 1**

```text
nums       = [1, 2, 4, 6]
operations = [[1, 3], [4, 7], [6, 1]]
result     = [3, 2, 7, 1]
```

**Example 2**

```text
nums       = [1, 2]
operations = [[1, 3], [2, 1], [3, 2]]
result     = [2, 1]
```

**Constraints:** `1 ≤ n, m ≤ 100000`. Array elements and operation values range from `1` through `1000000`. All values in `nums` are distinct. Every operation references an existing old value and a currently absent new value.

## Algorithm — Direct value-to-position map

Scanning `nums` for every operation would cost `O(n * m)` time, potentially 10 billion comparisons.

Instead, maintain an array `position` indexed directly by element value. Set `position[value] = index + 1` for values currently present in `nums`. The `+1` means that zero safely represents a value that is absent.

For each `[old, new]` operation:

1. Find the element in constant time using `storedIndex = position[old]`.
2. Replace it in the original array: `nums[storedIndex - 1] = new`.
3. Remove the obsolete mapping: `position[old] = 0`.
4. Insert the new mapping: `position[new] = storedIndex`.

An old value may be reused as a new value later, so it is essential to **remove its outdated mapping** before processing the next operation. The guarantees prevent map collisions.

### Example trace

| Operation | Array after replacement |
| --- | --- |
| Initial | `[1, 2, 4, 6]` |
| `1 → 3` | `[3, 2, 4, 6]` |
| `4 → 7` | `[3, 2, 7, 6]` |
| `6 → 1` | `[3, 2, 7, 1]` |

## Correctness argument

Initially, each value in `nums` is distinct and `position[value]` records exactly its original index plus one.

Assume the map correctly represents the array before an operation `[old, new]`. The problem guarantees `old` exists and `new` is absent, so `position[old]` points to exactly one location and no position already holds `new`. Replacing that location with `new`, deleting the mapping for `old`, and assigning the same position to `new` restores the invariant for the updated array, leaving all other positions untouched. By induction, the invariant holds after every operation; therefore the final array is exactly the required result.

## Complexity

Let `n = nums.length`, `m = operations.length`, and `U = 1,000,000` (maximum possible value).

- **Time:** `O(U + n + m)`. Zero-initializing the direct lookup table costs `O(U)`, followed by one pass through `nums` and one pass through `operations`.
- **Extra space:** `O(U)` for the lookup table. For C, C++, Java, and Rust the table uses approximately **4 MB**, excluding runtime/container overhead.

Since `U` is fixed by the constraints, the per-operation work is `O(1)` and the algorithm is linear in the input size after initialization.

**Alternative:** A hash map can give expected `O(n + m)` time and `O(n)` space without the fixed lookup table, but the direct-indexed approach is simple, deterministic, and comfortably fits the given constraints.

## Files — flat directory layout

| File | Language / purpose | LeetCode entry point |
| --- | --- | --- |
| `solution.c` | C | `int* arrayChange(int*, int, int**, int, int*, int*)` |
| `solution.cpp` | C++ | `Solution::arrayChange(vector<int>&, vector<vector<int>>& )` |
| `Solution.java` | Java | `Solution.arrayChange(int[], int[][])` |
| `solution.rs` | Rust | `Solution::array_change(Vec<i32>, Vec<Vec<i32>>)` |
| `test_cases.md` | Tests | Examples, edge cases, stress scenarios |
| `verify.py` | Test runner | Compile and validate every available language toolchain |

All files are at the **root of this ZIP**, not in separate language folders. Copy the contents of the individual solution file into the appropriate LeetCode language editor. `verify.py` creates temporary build files without modifying the solution files.

### Run verification

From the extracted directory:

```bash
python3 verify.py
```

Requires Python 3.8+. C uses `gcc`, C++ uses `g++`, Java uses `javac`/`java`, and Rust uses `rustc`. The script skips unavailable compilers and reports exactly which language implementations ran. It compares solutions to an independent direct-simulation oracle on small tests and to a reference map-based implementation on large cases.

## GitHub

You can copy this complete flat folder into your [LeetCode repository](https://github.com/fuhrdan/LeetCode) or keep the files together in a problem-number directory.
