# 2104. Sum of Subarray Ranges

**Difficulty:** Medium  
**Topics:** Array, Stack, Monotonic Stack  
**Problem:** [LeetCode 2104](https://leetcode.com/problems/sum-of-subarray-ranges/)

## Problem description

Given an integer array `nums`, return the sum of the ranges of all its
nonempty contiguous subarrays. The range of a subarray is its maximum
element minus its minimum element.

## Examples

| Input | Output |
| --- | ---: |
| `[1,2,3]` | 4 |
| `[1,3,3]` | 4 |
| `[4,-2,-3,4,1]` | 59 |
| `[7]` | 0 |
| `[-2,-2,-2]` | 0 |
| `[-1000000000,1000000000]` | 2000000000 |

## Constraints

- `1 <= nums.length <= 1000`
- `-1000000000 <= nums[i] <= 1000000000`

## Approach: Contribution counting with monotonic stacks

The sum of ranges equals the sum of subarray maximums minus the sum
of subarray minimums. Instead of enumerating subarrays, count the
contribution of each element as an extreme.

For an index m, let L and R be the nearest boundary indices that prevent
m from being the chosen maximum or minimum. The virtual missing
boundaries are -1 and n, respectively.

The number of subarrays for which m is the selected extreme is

```text
(m - L) * (R - m)
```

There are m-L possible starting positions and R-m possible ending
positions. Multiply this count by nums[m] to obtain its contribution.

### Maximums and minimums

To count maximums, maintain a strictly decreasing stack of indices and
pop when the current value is greater than or equal to the stack top.
The previous strictly greater element is L and the next greater-or-equal
element is R.

To count minimums, maintain a strictly increasing stack of indices and
pop when the current value is less than or equal to the stack top.
The previous strictly smaller element is L and the next smaller-or-equal
element is R.

In both passes:

1. When an index is popped, the current index supplies R and the new
   stack top supplies L (or -1 if the stack is empty).
2. Add the popped element's contribution using 64-bit arithmetic.
3. Push the current index unless it is the virtual end of the array.
4. At the virtual index n, pop all remaining indices without reading
   nums[n].

Return the maximum contribution sum minus the minimum contribution sum.

## Handling equal values

Using a strict comparison for the left boundary and a non-strict comparison
for the right boundary breaks ties consistently. Each subarray is assigned
to its rightmost occurrence of the maximum and its rightmost occurrence of
the minimum, preventing duplicate contributions.

## Correctness

For a selected index m, every subarray starting between L+1 and m,
and ending between m and R-1, has nums[m] as its extreme with the
chosen tie-breaking rule. Extending beyond either boundary would include
a stronger extreme or an equal extreme to the right. These restrictions
are necessary and sufficient, so the contribution formula counts exactly
the appropriate subarrays.

The monotonic stack finds the required boundaries when it pops each
index. Since every subarray has exactly one selected maximum and minimum,
subtracting the contribution sums gives the exact sum of all ranges.

## Complexity

- **Time:** O(n), because each index is pushed and popped once per pass.
- **Auxiliary space:** O(n) for the stack. The C stack is sized for the
  specified maximum input length of 1000.
- **Input mutation:** None.
- Signed 64-bit arithmetic is necessary: the answer can be much greater
  than 2^31-1, and products must be widened before multiplication.

## Implementations

| Language | Source |
| --- | --- |
| C | [2104.c](2104.c) |
| C++ | [2104.cpp](2104.cpp) |
| Java | [2104.java](2104.java) |
| Rust | [2104.rs](2104.rs) |

The implementations use LeetCode submission signatures. LeetCode supplies
the Solution type for Rust.
