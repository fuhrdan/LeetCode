#include <vector>
using namespace std;

class ProductOfNumbers {
    vector<int> prefix; // prefix[0] = 1; products since the most recent zero.

public:
    ProductOfNumbers() {
        prefix.reserve(40001); // Prevent reallocation within the call limit.
        prefix.push_back(1);
    }

    void add(int num) {
        if (num == 0) {
            // The next prefix-product segment begins after this zero.
            prefix.clear();
            prefix.push_back(1);
        } else {
            prefix.push_back(prefix.back() * num);
        }
    }

    int getProduct(int k) {
        // Too few values since the last zero: requested product includes zero.
        if (k >= static_cast<int>(prefix.size())) return 0;
        int last = static_cast<int>(prefix.size()) - 1;
        return prefix[last] / prefix[last - k];
    }
};
