struct ProductOfNumbers {
    // Products since the latest zero. First entry is always 1.
    prefix: Vec<i32>,
}

impl ProductOfNumbers {
    fn new() -> Self {
        // Enough capacity for all add calls within LeetCode's 40,000-call limit.
        let mut prefix = Vec::with_capacity(40001);
        prefix.push(1);
        Self { prefix }
    }

    fn add(&mut self, num: i32) {
        if num == 0 {
            self.prefix.clear();
            self.prefix.push(1);
        } else {
            let next = self.prefix[self.prefix.len() - 1] * num;
            self.prefix.push(next);
        }
    }

    fn get_product(&self, k: i32) -> i32 {
        let k = k as usize;
        if k >= self.prefix.len() {
            return 0;
        }
        let last = self.prefix.len() - 1;
        self.prefix[last] / self.prefix[last - k]
    }
}
