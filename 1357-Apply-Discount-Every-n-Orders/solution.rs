struct Cashier {
    n: i32,
    discount: i32,
    orders_since_discount: i32,
    price_by_id: [i64; 201],
}

impl Cashier {
    fn new(n: i32, discount: i32, products: Vec<i32>, prices: Vec<i32>) -> Self {
        let mut price_by_id = [0i64; 201];
        for (id, price) in products.iter().zip(prices.iter()) {
            price_by_id[*id as usize] = *price as i64;
        }
        Self {
            n,
            discount,
            orders_since_discount: 0,
            price_by_id,
        }
    }

    fn get_bill(&mut self, product: Vec<i32>, amount: Vec<i32>) -> f64 {
        let subtotal: i64 = product.iter().zip(amount.iter())
            .map(|(id, qty)| self.price_by_id[*id as usize] * (*qty as i64))
            .sum();

        self.orders_since_discount += 1;
        if self.orders_since_discount == self.n {
            self.orders_since_discount = 0;
            (subtotal as f64) * ((100 - self.discount) as f64) / 100.0
        } else {
            subtotal as f64
        }
    }
}
