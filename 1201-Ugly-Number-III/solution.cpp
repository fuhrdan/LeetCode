#include <cstdint>
#include <numeric>
using namespace std;

class Solution {
    static int64_t lcm64(int64_t a, int64_t b) {
        return a / gcd(a, b) * b;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        const int64_t A = a, B = b, C = c;
        const int64_t ab = lcm64(A, B);
        const int64_t ac = lcm64(A, C);
        const int64_t bc = lcm64(B, C);
        const int64_t abc = lcm64(ab, C);

        int64_t low = 1, high = 2000000000LL;
        while (low < high) {
            const int64_t mid = low + (high - low) / 2;
            const int64_t count = mid / A + mid / B + mid / C
                                - mid / ab - mid / ac - mid / bc
                                + mid / abc;
            if (count >= n) high = mid;
            else low = mid + 1;
        }
        return static_cast<int>(low);
    }
};
