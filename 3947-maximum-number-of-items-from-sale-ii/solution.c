#include <stdint.h>
#include <stdlib.h>

typedef struct {
    int factor;
    int price;
} Item;

static int compare_by_price(const void *a, const void *b) {
    const Item *x = (const Item *)a;
    const Item *y = (const Item *)b;
    return (x->price > y->price) - (x->price < y->price);
}

// LeetCode 3947: items[i] = {factor_i, price_i}.
int maximumSaleItems(int **items, int itemsSize, int *itemsColSize, int budget) {
    (void)itemsColSize; // LeetCode supplies column sizes; each row has two.

    int maxFactor = 0;
    int minPrice = INT32_MAX;
    for (int i = 0; i < itemsSize; ++i) {
        if (items[i][0] > maxFactor) maxFactor = items[i][0];
        if (items[i][1] < minPrice) minPrice = items[i][1];
    }

    int *freq = (int *)calloc((size_t)maxFactor + 1, sizeof(int));
    int *multiples = (int *)calloc((size_t)maxFactor + 1, sizeof(int));
    Item *sorted = (Item *)malloc((size_t)itemsSize * sizeof(Item));
    if (!freq || !multiples || !sorted) {
        free(freq);
        free(multiples);
        free(sorted);
        return 0;
    }

    for (int i = 0; i < itemsSize; ++i) {
        sorted[i] = (Item){items[i][0], items[i][1]};
        ++freq[items[i][0]];
    }

    // Number of item TYPES whose factor is a multiple of f, including itself.
    for (int f = 1; f <= maxFactor; ++f) {
        if (freq[f] == 0) continue;
        for (int multiple = f; multiple <= maxFactor; multiple += f) {
            multiples[f] += freq[multiple];
        }
    }

    qsort(sorted, (size_t)itemsSize, sizeof(Item), compare_by_price);

    int64_t remaining = budget;
    int64_t answer = 0;
    for (int i = 0; i < itemsSize; ++i) {
        int64_t price = sorted[i].price;
        if (price >= 2LL * minPrice) break;

        // A purchased copy can earn one gift for each distinct OTHER item type,
        // but each ordered (source, target) pair can be used only once.
        int64_t giftCapacity = (int64_t)multiples[sorted[i].factor] - 1;
        int64_t take = remaining / price;
        if (take > giftCapacity) take = giftCapacity;
        remaining -= take * price;
        answer += 2 * take;
    }

    // Every remaining purchase should be of a cheapest item (value >= 1).
    answer += remaining / minPrice;

    free(freq);
    free(multiples);
    free(sorted);
    return (int)answer; // At most 2 * budget <= 2,000,000,000.
}
