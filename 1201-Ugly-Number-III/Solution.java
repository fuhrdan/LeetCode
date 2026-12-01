class Solution {
    private static long gcd(long a, long b) {
        while (b != 0) {
            long remainder = a % b;
            a = b;
            b = remainder;
        }
        return a;
    }

    private static long lcm(long a, long b) {
        return (a / gcd(a, b)) * b;
    }

    public int nthUglyNumber(int n, int a, int b, int c) {
        long A = a, B = b, C = c;
        long ab = lcm(A, B);
        long ac = lcm(A, C);
        long bc = lcm(B, C);
        long abc = lcm(ab, C);

        long low = 1, high = 2_000_000_000L;
        while (low < high) {
            long mid = low + (high - low) / 2;
            long count = mid / A + mid / B + mid / C
                       - mid / ab - mid / ac - mid / bc
                       + mid / abc;
            if (count >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        return (int) low;
    }
}
