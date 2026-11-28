# LeetCode 3947 — Maximum Number of Items From Sale II

**Difficulty:** Medium  
**Problem:** https://leetcode.com/problems/maximum-number-of-items-from-sale-ii/  
**Languages:** C, C++, Java, Rust

## Problem

You have `n` item **types**. Type `i` has `factor[i]` and `price[i]`, and you can purchase unlimited copies with a total spending limit of `budget`.

Each **purchased** copy of type `i` can grant **at most one** free copy of a different type `j` if `factor[j]` is divisible by `factor[i]`. Each ordered pair of distinct item types `(i, j)` can grant **at most one** free copy in total, no matter how many copies of `i` you buy. Different source types can independently grant a copy of the same target type.

Return the maximum count of purchased **plus** free item copies.

### Examples

**Example 1:**

```text
items = [[1,6],[2,4],[3,5]], budget = 19
Output: 5
```

Buy two copies of type 0 and one copy of type 1 for `2*6+4 = 16`. The two type-0 purchases grant free copies of types 1 and 2. Total: **3 purchased + 2 free = 5**.

**Example 2:**

```text
items = [[2,8],[1,10],[6,6],[4,12],[5,20],[5,17]], budget = 35
Output: 7
```

Buy two copies of factor-2 type, one factor-1 type, and one factor-6 type for 32. The factor-2 purchases grant factor-6 and factor-4 copies, and the factor-1 purchase grants another factor-6 copy. Total: **4 purchased + 3 free = 7**.

### Constraints

- `1 <= n <= 100,000`
- `items[i] = [factor[i], price[i]]`
- `1 <= factor[i] <= n`
- `1 <= price[i] <= 1,000,000,000`
- `1 <= budget <= 1,000,000,000`

## Approach — factor sieve + greedy batches

### 1. Count available gifts by divisibility

Let `freq[f]` be the number of **item types** (distinct indices) with factor `f`. For each factor `f`, count all item types with a factor divisible by `f`:

```text
multiples[f] = freq[f] + freq[2*f] + freq[3*f] + ...
```

This is computed efficiently using a multiples loop (a sieve-like technique), instead of checking every ordered pair of items.

For an item type with factor `f`, its number of eligible **other** types is:

```text
giftCapacity = multiples[f] - 1
```

**Important:** Two distinct types with equal factors can give each other free copies. Subtract **one**, not `freq[f]`, because only the source item itself is excluded.

### 2. Turn the problem into marginal purchase values

If type `i` has `g` eligible other types and you buy `c` copies, you obtain:

```text
copies obtained from type i = c + min(c, g)
```

Thus its first `g` purchases each have value **2** (one paid + one free), and any later purchases each have value **1** (only paid).

Let `pMin` be the minimum price across all types. All value-1 purchases can be made from a minimum-price item. A value-2 purchase costing `p >= 2*pMin` cannot help: for the same or lower cost, two cheapest purchases provide at least two copies.

### 3. Buy helpful value-2 units in ascending price order

1. Sort the item types by purchase price.
2. For each type with `price < 2*pMin`, buy up to `giftCapacity` **boosted** copies, subject to the remaining budget.
3. Count **2 copies** for each boosted purchase.
4. Spend the remaining budget on **value-1** purchases at the minimum price.

Perform step 2 in **batches**, using `take = min(giftCapacity, remainingBudget / price)`; never expand huge purchase counts into individual objects.

Pseudocode:

```text
pMin = min(price[i])
build freq and multiples arrays
sort items by price
remaining = budget
answer = 0

for (factor, price) in sorted(items):
    if price >= 2*pMin:
        break
    capacity = multiples[factor] - 1
    take = min(capacity, remaining // price)
    answer += 2 * take
    remaining -= take * price

answer += remaining // pMin
return answer
```

### Why greedy is correct

Each purchased copy has a marginal contribution of either 2 (a copy with an available distinct free target) or 1 (without a target). All value-1 purchases cost at least `pMin`, and they can be replaced by minimum-price purchases without losing value.

Suppose we select exactly `t` value-2 purchases. Their minimum total cost is the sum `C(t)` of the **t cheapest** available boosted units, so the maximum possible total count for that `t` is bounded by:

```text
2*t + floor((budget - C(t)) / pMin)
```

provided `C(t) <= budget`. Choosing these cheapest boosted units and filling any leftover budget with minimum-price purchases achieves at least that bound (and may grant extra gifts, which only helps).

For the next boosted unit of cost `p < 2*pMin`, if it fits in the budget, the expression changes by:

```text
+2 + floor((remaining - p)/pMin) - floor(remaining/pMin) >= 0
```

because spending less than `2*pMin` can remove at most two minimum-price purchases. Therefore taking the next cheapest eligible boosted unit never reduces the attainable total. Repeating until none is affordable achieves an optimal total.

The rule is based on **distinct item type indices**, so repeated factors are handled by the frequency array, not by deduplicating factors.

### Complexity

Let `n` be the number of item types and `F = max(factor[i]) <= n`.

| Step | Time |
| --- | --- |
| Build frequencies | `O(n)` |
| Sum counts over factor multiples | `O(F log F)` |
| Sort item types by price | `O(n log n)` |
| Process purchase batches | `O(n)` |
| **Total** | **`O(n log n + F log F) = O(n log n)`** |

**Auxiliary space:** `O(n + F) = O(n)` for the sorted item list (C), frequency and multiples arrays, and/or sort storage.

Use 64-bit arithmetic for intermediate purchase counts, budgets, and totals. The final answer fits a 32-bit signed integer: every paid copy costs at least 1, and each paid copy gives at most one free copy, so the answer is at most `2*budget <= 2,000,000,000`.

## Files — all in one folder

```text
README.md
solution.c
solution.cpp
Solution.java
solution.rs
test_cases.md
verify.py
```

| Language | LeetCode entry point | File |
| --- | --- | --- |
| C | `int maximumSaleItems(int** items, int itemsSize, int* itemsColSize, int budget)` | `solution.c` |
| C++ | `Solution::maximumSaleItems(vector<vector<int>>& items, int budget)` | `solution.cpp` |
| Java | `Solution.maximumSaleItems(int[][] items, int budget)` | `Solution.java` |
| Rust | `Solution::maximum_sale_items(Vec<Vec<i32>>, i32)` | `solution.rs` |

Copy the contents of the corresponding file into the language editor on LeetCode. **Do not paste `verify.py`**; it contains separate local test drivers.

## Run tests locally

You need Python 3 and whichever language toolchains you want to check:

```bash
python verify.py
```

Or run a shorter check:

```bash
python verify.py --quick
```

`verify.py` compiles C with GCC, C++ with G++, Java with `javac`, and Rust with `rustc` **when available**. It reports missing compilers as **SKIP**, not PASS. It generates deterministic randomized tests, compares small cases with an independent exact budget dynamic program, and runs maximum-size stress tests. Nothing is written outside a temporary build directory.

### Verification status of this release

- **C:** 2,124 full-suite cases passed.
- **C++:** 2,124 full-suite cases passed.
- **Java:** 2,124 full-suite cases passed.
- **Rust:** LeetCode-compatible implementation included; not compiled in the build environment because `rustc` was unavailable.

## GitHub

All files are placed at the **root of the ZIP** — no separate language folders. Extract into a suitable directory in your LeetCode repository, commit, and push.
