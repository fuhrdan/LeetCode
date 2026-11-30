class Cashier {
    private final int n;
    private final int discount;
    private int ordersSinceDiscount;
    private final int[] priceById = new int[201];

    public Cashier(int n, int discount, int[] products, int[] prices) {
        this.n = n;
        this.discount = discount;
        for (int i = 0; i < products.length; i++) {
            priceById[products[i]] = prices[i];
        }
    }

    public double getBill(int[] product, int[] amount) {
        long subtotal = 0;
        for (int i = 0; i < product.length; i++) {
            subtotal += (long) priceById[product[i]] * amount[i];
        }

        ordersSinceDiscount++;
        if (ordersSinceDiscount == n) {
            ordersSinceDiscount = 0;
            return (double) subtotal * (100 - discount) / 100.0;
        }
        return (double) subtotal;
    }
}
