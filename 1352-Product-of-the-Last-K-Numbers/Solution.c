#define INITIAL_CAPACITY 10

typedef struct {
    int *prefixProducts;
    int size;
    int capacity;
} ProductOfNumbers;

ProductOfNumbers* productOfNumbersCreate() {
    ProductOfNumbers* obj = (ProductOfNumbers*)malloc(sizeof(ProductOfNumbers));
    obj->capacity = INITIAL_CAPACITY;
    obj->prefixProducts = (int*)malloc(obj->capacity * sizeof(int));
    obj->size = 0;
    obj->prefixProducts[0] = 1; // Initial product for easier calculations
    return obj;
}

void productOfNumbersAdd(ProductOfNumbers* obj, int num) {
    if (obj->size + 1 >= obj->capacity) {
        obj->capacity *= 2; // Double the capacity
        obj->prefixProducts = (int*)realloc(obj->prefixProducts, obj->capacity * sizeof(int));
    }

    if (num == 0) {
        obj->size = 0; // Reset on zero
        obj->prefixProducts[0] = 1;
    } else {
        obj->prefixProducts[obj->size + 1] = obj->prefixProducts[obj->size] * num;
        obj->size++;
    }
}

int productOfNumbersGetProduct(ProductOfNumbers* obj, int k) {
    if (k > obj->size) {
        return 0;
    }
    return obj->prefixProducts[obj->size] / obj->prefixProducts[obj->size - k];
}

void productOfNumbersFree(ProductOfNumbers* obj) {
    free(obj->prefixProducts);
    free(obj);
}
/**
 * Your ProductOfNumbers struct will be instantiated and called as such:
 * ProductOfNumbers* obj = productOfNumbersCreate();
 * productOfNumbersAdd(obj, num);
 
 * int param_2 = productOfNumbersGetProduct(obj, k);
 
 * productOfNumbersFree(obj);
*/