# LeetCode 1352 — Product of the Last K Numbers

**Difficulty:** Medium  
**Problem:** https://leetcode.com/problems/product-of-the-last-k-numbers/  
**Languages:** C, C++, Java, Rust

## Problem

Implement a stream of nonnegative integers with two operations:

- `add(num)` appends `num` to the stream.
- `getProduct(k)` returns the product of the latest `k` numbers.

The stream always contains at least `k` numbers when `getProduct(k)` is called. The challenge is to support **both operations in O(1) time**, rather than multiplying the last `k` numbers for every query.

### Official example

```text
ProductOfNumbers p = new ProductOfNumbers();
p.add(3);    // [3]
p.add(0);    // [3, 0]
p.add(2);    // [3, 0, 2]
p.add(5);    // [3, 0, 2, 5]
p.add(4);    // [3, 0, 2, 5, 4]
p.getProduct(2); // 20, from 5 * 4
p.getProduct(3); // 40, from 2 * 5 * 4
p.getProduct(4); //  0, because the range contains 0
p.add(8);    // [3, 0, 2, 5, 4, 8]
p.getProduct(2); // 32, from 4 * 8
```

**Constraints:** `0 <= num <= 100`; `1 <= k <= 40,000`; at most 40,000 calls to `add` and `getProduct` in a test sequence. Contiguous products are guaranteed to fit in signed 32-bit integers.

## Approach: prefix products with zero resets

Maintain an array `prefix` of the cumulative products **since the most recent zero**. Start with `[1]`, a multiplicative identity.

When a nonzero number `x` is added:

```text
prefix.append(prefix.last * x)
```

When zero is added, reset the array to `[1]`. A range including zero has product zero, so products from before that zero are no longer needed.

To query the latest `k` numbers:

1. If `k >= prefix.length`, then there are fewer than `k` nonzero numbers after the last zero, so the range includes zero. Return `0`.
2. Otherwise return `prefix[last] / prefix[last - k]`, with `last = prefix.length - 1`.

The denominator is nonzero because the prefix array is reset whenever a zero is added. The division is exact because it cancels the product of elements preceding the requested suffix.

### Worked example

After `add(3), add(0), add(2), add(5), add(4)`, the prefix-product array is:

```text
[1, 2, 10, 40]
```

- `getProduct(2) = 40 / 2 = 20`
- `getProduct(3) = 40 / 1 = 40`
- `getProduct(4) = 0`, because `4 >= prefix.length` and the range includes the earlier zero.

## Correctness proof

**Invariant:** After processing any number of calls to `add`, `prefix[0] = 1` and, for every `j > 0`, `prefix[j]` equals the product of the first `j` elements since the most recently added zero.

Initially the stream is empty and `prefix = [1]`, so the invariant holds. Adding a nonzero integer multiplies the previous cumulative product by that integer, preserving the invariant. Adding zero resets the nonzero suffix and the prefix array to `[1]`, also preserving it.

For a `getProduct(k)` call, if the most recent zero falls within the last `k` elements, the answer is zero and the prefix array has at most `k` entries. Otherwise, the last `k` elements all lie in the current nonzero suffix; dividing its final cumulative product by the cumulative product up to `k` places earlier gives exactly the desired suffix product. Therefore both query cases return the correct answer.

## Complexity

| Operation | Time | Additional space |
| --- | --- | --- |
| Constructor | O(1) with respect to stream size | O(40,000) allocated capacity |
| `add(num)` | **O(1)** | O(1) per retained nonzero element |
| `getProduct(k)` | **O(1)** | O(1) |
| Total | O(number of calls) | O(40,000) maximum |

These implementations reserve or allocate space for the maximum number of operations at initialization, so a later `add` cannot trigger a capacity growth. C++, C, Java, and Rust maintain the same prefix-product invariant.

## Files (flat folder: no language subdirectories)

```text
README.md
solution.c
solution.cpp
ProductOfNumbers.java
solution.rs
test_cases.md
verify.py
```

### LeetCode entry points

| Language | File | Class/functions |
| --- | --- | --- |
| C | `solution.c` | `productOfNumbersCreate`, `productOfNumbersAdd`, `productOfNumbersGetProduct`, `productOfNumbersFree` |
| C++ | `solution.cpp` | `ProductOfNumbers`, `add`, `getProduct` |
| Java | `ProductOfNumbers.java` | `ProductOfNumbers`, `add`, `getProduct` |
| Rust | `solution.rs` | `ProductOfNumbers::new`, `add`, `get_product` |

Copy the corresponding source file into LeetCode's editor. Do not include a `main` function; LeetCode supplies its own driver.

## Local verification

From this directory run:

```bash
python verify.py
```

The script generates a deterministic collection of tests, including the official example, many zero-related edge cases, randomized streams checked against a direct reference implementation, and a near-limit stress case. It compiles and runs each language for which the compiler is available (`gcc`, `g++`, `javac`/`java`, `rustc`), and reports which compilers it skipped. Build files are created in a temporary directory, so the repository stays clean.

## GitHub repository

Add this directory to your LeetCode solutions repository: https://github.com/fuhrdan/LeetCode

The ZIP contains the seven files **directly in its root**, not inside language-specific subfolders.
