#include <stdlib.h>

typedef struct {
    int n;
    int discount;
    int ordersSinceDiscount;
    int priceById[201];
} Cashier;

Cashier* cashierCreate(int n, int discount,
                       int* products, int productsSize,
                       int* prices, int pricesSize) {
    (void)pricesSize;  /* The problem guarantees matching lengths. */

    Cashier* cashier = (Cashier*)calloc(1, sizeof(Cashier));
    if (cashier == NULL) return NULL;

    cashier->n = n;
    cashier->discount = discount;
    for (int i = 0; i < productsSize; ++i) {
        cashier->priceById[products[i]] = prices[i];
    }
    return cashier;
}

double cashierGetBill(Cashier* obj, int* product, int productSize,
                      int* amount, int amountSize) {
    (void)amountSize;  /* The problem guarantees matching lengths. */

    long long subtotal = 0;
    for (int i = 0; i < productSize; ++i) {
        subtotal += (long long)obj->priceById[product[i]] * amount[i];
    }

    ++obj->ordersSinceDiscount;
    if (obj->ordersSinceDiscount == obj->n) {
        obj->ordersSinceDiscount = 0;
        return (double)subtotal * (100 - obj->discount) / 100.0;
    }
    return (double)subtotal;
}

void cashierFree(Cashier* obj) {
    free(obj);
}

/*
 * LeetCode calls:
 * Cashier* obj = cashierCreate(n, discount, products, productsSize,
 *                              prices, pricesSize);
 * double bill = cashierGetBill(obj, product, productSize, amount, amountSize);
 * cashierFree(obj);
 */
