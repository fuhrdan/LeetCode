#include <stdint.h>

static int64_t gcd64(int64_t a, int64_t b) {
    while (b != 0) {
        int64_t remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

static int64_t lcm64(int64_t a, int64_t b) {
    return (a / gcd64(a, b)) * b;
}

static int64_t count_ugly(int64_t x, int64_t a, int64_t b, int64_t c,
                          int64_t ab, int64_t ac, int64_t bc, int64_t abc) {
    return x / a + x / b + x / c
         - x / ab - x / ac - x / bc
         + x / abc;
}

int nthUglyNumber(int n, int a, int b, int c) {
    int64_t A = a, B = b, C = c;
    int64_t ab = lcm64(A, B);
    int64_t ac = lcm64(A, C);
    int64_t bc = lcm64(B, C);
    int64_t abc = lcm64(ab, C);

    int64_t low = 1;
    int64_t high = 2000000000LL;  // Guaranteed upper bound.

    while (low < high) {
        int64_t mid = low + (high - low) / 2;
        if (count_ugly(mid, A, B, C, ab, ac, bc, abc) >= n) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    return (int)low;
}
