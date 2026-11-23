class ProductOfNumbers {
    // At most 40,000 calls. Fixed capacity gives worst-case O(1) add/getProduct.
    private final int[] prefix = new int[40001];
    private int length = 1;

    public ProductOfNumbers() {
        prefix[0] = 1;
    }

    public void add(int num) {
        if (num == 0) {
            length = 1;
            prefix[0] = 1;
        } else {
            prefix[length] = prefix[length - 1] * num;
            length++;
        }
    }

    public int getProduct(int k) {
        if (k >= length) return 0;
        int last = length - 1;
        return prefix[last] / prefix[last - k];
    }
}
