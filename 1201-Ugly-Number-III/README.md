# 1201. Ugly Number III

**Difficulty:** Medium  
**LeetCode:** https://leetcode.com/problems/ugly-number-iii/

Solutions in **C, C++, Java, and Rust**, all in this directory and ready to paste into the corresponding LeetCode editors.

## Problem

An **ugly number** is a positive integer divisible by at least one of `a`, `b`, or `c`. Given four positive integers `n`, `a`, `b`, and `c`, find the **nth smallest** ugly number.

| Input | Output | Explanation |
| --- | ---: | --- |
| `n=3, a=2, b=3, c=5` | `4` | First values are `2, 3, 4` |
| `n=4, a=2, b=3, c=4` | `6` | First values are `2, 3, 4, 6` |
| `n=5, a=2, b=11, c=13` | `10` | First values are `2, 4, 6, 8, 10` |

**Constraints:**

- `1 <= n, a, b, c <= 10^9`.
- `a * b * c <= 10^18`.
- The result is guaranteed to be at most `2 * 10^9`.

## Approach: binary search + inclusion–exclusion

Generating every ugly number is too slow for `n` as large as `10^9`. Instead, ask how many ugly numbers are **at most `x`**.

Multiples of `a` contribute `floor(x/a)`; likewise for `b` and `c`. Subtract overlaps counted twice using the pairwise least common multiples (LCMs), then add back the overlap of all three:

```text
count(x) = floor(x/a) + floor(x/b) + floor(x/c)
         - floor(x/lcm(a,b))
         - floor(x/lcm(a,c))
         - floor(x/lcm(b,c))
         + floor(x/lcm(a,b,c))
```

The target is the **smallest** `x` with `count(x) >= n`.

1. Compute the three pairwise LCMs and the three-way LCM once, using `lcm(x,y) = x / gcd(x,y) * y`.
2. Binary search the guaranteed answer interval `[1, 2_000_000_000]`.
3. If `count(mid) >= n`, keep the left half (`high = mid`); otherwise move right (`low = mid + 1`).
4. Return `low` when the bounds converge.

### Why this is correct

**Counting:** Inclusion–exclusion counts each positive integer divisible by any of `a`, `b`, or `c` exactly once, regardless of shared factors or equal divisors.

**Searching:** `count(x)` is nondecreasing. The nth ugly number is precisely the smallest `x` for which `count(x) >= n`. The binary-search invariant maintains that the answer lies in `[low, high]`. Every iteration shrinks this interval without discarding the smallest qualifying number, so the final value is the answer.

### Integer overflow prevention

Although the final answer fits in 32 bits, intermediate calculations may not:

- A pairwise or three-way LCM can be as large as `10^18`.
- The intermediate sum `x/a + x/b + x/c` can exceed signed 32-bit limits.
- Compute LCM as **`(a / gcd(a,b)) * b`**, with 64-bit inputs, to prevent unnecessary multiplication overflow.

All four solutions use **64-bit integer arithmetic** for LCMs, counts, and binary-search bounds. The guarantee `a*b*c <= 10^18` keeps the LCMs within a signed 64-bit integer.

## Complexity

Let `U = 2_000_000_000` and `V = max(a,b,c)`.

- **Time:** `O(log V + log U)`, for a constant number of Euclidean GCDs and at most 31 binary-search iterations, each with constant-time arithmetic.
- **Auxiliary space:** `O(1)`.

## Files — flat folder structure

| File | Language / purpose | LeetCode entry point |
| --- | --- | --- |
| `solution.c` | C | `int nthUglyNumber(int n, int a, int b, int c)` |
| `solution.cpp` | C++17 | `Solution::nthUglyNumber(int n, int a, int b, int c)` |
| `Solution.java` | Java | `Solution.nthUglyNumber(int n, int a, int b, int c)` |
| `solution.rs` | Rust | `Solution::nth_ugly_number(n, a, b, c)` |
| `test_cases.md` | Documented sample and edge cases | — |
| `verify.py` | Compile and verify submissions against independent references | — |
| `README.md` | This documentation | — |

## Running tests

With Python 3.9+ and the desired language toolchains installed:

```bash
python3 verify.py
```

The script generates deterministic cases; checks small results against a **brute-force enumerator**; checks larger cases against a separately implemented, arbitrary-precision inclusion–exclusion oracle; compiles the available C, C++, Java, and Rust implementations; and checks their outputs. It reports a skip for a language whose compiler is not installed.

**LeetCode submission:** Copy only the contents of your selected language source file into the LeetCode editor. The C function and the C++/Java/Rust `Solution` methods follow LeetCode's required signatures. No `main` function is included in the submission files.
