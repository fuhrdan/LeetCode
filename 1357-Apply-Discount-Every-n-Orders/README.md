# LeetCode 1357 — Apply Discount Every n Orders

**Difficulty:** Medium  
**Problem:** https://leetcode.com/problems/apply-discount-every-n-orders/

## Problem summary

Implement a `Cashier` that tracks sequential customer orders. Each product has a unique integer ID and a fixed price. For each order, multiply purchased quantities by their prices and sum the results. **Every `n`th order** receives a `discount`-percent reduction; all other orders pay full price. The discount cycle repeats after each `n`th customer.

- `1 <= n <= 10,000`
- `0 <= discount <= 100`
- At most 200 products, with unique IDs in `[1, 200]` and prices in `[1, 1000]`
- Each order contains 1–200 distinct products, with quantities in `[1, 1000]`
- At most 1,000 calls to `getBill`
- Floating-point answers are accepted within `1e-5`

## Example

```text
Cashier(n=3, discount=50,
        products=[1,2,3,4,5,6,7],
        prices=  [100,200,300,400,300,200,100])

getBill([1,2], [1,2])                 ->  500.0  (order 1)
getBill([3,7], [10,10])               -> 4000.0  (order 2)
getBill([1,2,3,4,5,6,7], [1,1,1,1,1,1,1])
                                        ->  800.0  (order 3: 50% off)
getBill([4], [10])                    -> 4000.0  (order 4)
getBill([7,3], [10,10])               -> 4000.0  (order 5)
getBill([7,5,3,1,6,4,2], [10,10,10,9,9,9,7])
                                        -> 7350.0  (order 6: 50% off)
getBill([2,3,5], [5,3,2])            -> 2500.0  (order 7)
```

## Approach — direct price lookup and a repeating counter

1. In the constructor, populate a fixed-size **price lookup table** `priceById[201]` so the cost of any product is available in constant time.
2. On each `getBill(product, amount)` call, compute its subtotal:

   `subtotal = sum(priceById[product[i]] * amount[i])`

3. Increment the number of orders since the last discount.
4. If the counter reaches `n`, apply `subtotal * (100 - discount) / 100.0`, then reset the counter to zero; otherwise return the subtotal.

The counter counts **orders**, not the number of products or the amount purchased. A 0% discount leaves every bill unchanged; 100% makes precisely every `n`th bill zero. Accumulation uses a 64-bit integer before converting to a floating-point result.

### Why this is correct

Initially, zero orders have been processed since the most recent discounted order. After each order, the counter increases by one. If fewer than `n` orders have been processed in the current cycle, returning the exact subtotal is correct. At exactly `n`, the current order is a multiple-of-`n` customer, so the required discount is applied and the counter resets, restoring the invariant for the next cycle. The lookup table returns each product's supplied price, so the calculated subtotal matches the problem definition. By induction over customer orders, every returned bill is correct.

## Complexity

Let `P` be the number of products in the store and `m` be the number of distinct products in the current bill.

| Operation | Time | Additional space |
| --- | --- | --- |
| Constructor | `O(P + 201)` | `O(201)` |
| `getBill` | **`O(m)`** | **`O(1)`** |

Because product IDs are restricted to 1–200, the fixed lookup table is `O(1)` space with respect to the number of orders. It is impossible to compute a bill without reading its `m` listed items.

## Files — flat folder structure

| File | Language | LeetCode entry point |
| --- | --- | --- |
| `solution.c` | C | `cashierCreate`, `cashierGetBill`, `cashierFree` |
| `solution.cpp` | C++ | `Cashier(int, int, vector<int>&, vector<int>&)`, `getBill` |
| `Cashier.java` | Java | `Cashier(int, int, int[], int[])`, `getBill` |
| `solution.rs` | Rust | `Cashier::new`, `Cashier::get_bill` |
| `test_cases.md` | Markdown | Test cases and edge conditions |
| `verify.py` | Python 3 | Standalone cross-language verification harness |

All files are **at the root of this ZIP**—there are no language-specific subfolders. Copy the contents of the desired source file into the matching LeetCode language editor. No extra `main` functions are included in the submission files.

## Run automated tests

From the extracted folder:

```bash
python3 verify.py
```

The verifier creates **temporary** test drivers and compiles/runs them using `gcc`, `g++`, `javac`/`java`, and `rustc` when available. It checks floating-point output against an independent Python reference implementation, includes the official example, exercises randomized cases, and covers a 1,000-order stress scenario. It skips languages without an installed compiler, and fails if an available implementation produces the wrong result.

## Repository

Ready to add to [fuhrdan/LeetCode](https://github.com/fuhrdan/LeetCode) as problem **1357**.
