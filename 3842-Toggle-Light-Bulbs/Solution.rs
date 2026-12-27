impl Solution {
    pub fn toggle_light_bulbs(bulbs: Vec<i32>) -> Vec<i32> {
        let mut on = [false; 101];

        for bulb in bulbs {
            let b = bulb as usize;
            on[b] = !on[b];
        }

        let mut result = Vec::new();
        for b in 1..=100 {
            if on[b] {
                result.push(b as i32);
            }
        }

        result
    }
}
