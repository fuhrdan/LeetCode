use std::collections::HashMap;

impl Solution {
    pub fn kth_distinct(arr: Vec<String>, mut k: i32) -> String {
        let mut freq: HashMap<&str, usize> = HashMap::with_capacity(arr.len());

        for word in &arr {
            *freq.entry(word.as_str()).or_insert(0) += 1;
        }

        for word in &arr {
            if freq.get(word.as_str()) == Some(&1) {
                k -= 1;
                if k == 0 {
                    return word.to_string();
                }
            }
        }

        String::new()
    }
}
