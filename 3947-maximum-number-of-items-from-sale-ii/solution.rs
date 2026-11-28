impl Solution {
    pub fn maximum_sale_items(mut items: Vec<Vec<i32>>, budget: i32) -> i32 {
        let max_factor = items.iter().map(|item| item[0]).max().unwrap() as usize;

        let mut freq = vec![0_i32; max_factor + 1];
        let mut multiples = vec![0_i32; max_factor + 1];
        for item in &items {
            freq[item[0] as usize] += 1;
        }

        // Count eligible target item types, including the source itself.
        for f in 1..=max_factor {
            if freq[f] == 0 {
                continue;
            }
            let mut multiple = f;
            while multiple <= max_factor {
                multiples[f] += freq[multiple];
                multiple += f;
            }
        }

        items.sort_unstable_by_key(|item| item[1]);
        let min_price = items[0][1] as i64;
        let mut remaining = budget as i64;
        let mut answer = 0_i64;

        for item in items {
            let price = item[1] as i64;
            if price >= 2 * min_price {
                break;
            }

            // Exclude the source; each other item type gives at most one gift.
            let gift_capacity = multiples[item[0] as usize] as i64 - 1;
            let take = gift_capacity.min(remaining / price);
            answer += 2 * take;
            remaining -= take * price;
        }

        answer += remaining / min_price;
        answer as i32
    }
}
