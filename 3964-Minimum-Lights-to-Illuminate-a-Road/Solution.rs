impl Solution {
    pub fn min_lights(lights: Vec<i32>) -> i32 {
        let n = lights.len();
        let mut ends = vec![0usize; n];

        for (i, &value) in lights.iter().enumerate() {
            if value == 0 {
                continue;
            }

            let v = value as usize;
            let left = i.saturating_sub(v);
            let right = (i + v + 1).min(n);
            ends[left] = ends[left].max(right);
        }

        let mut answer = 0;
        let mut reach = 0usize;
        for (i, &end) in ends.iter().enumerate() {
            reach = reach.max(end);
            if i >= reach {
                answer += 1;
                reach = (i + 3).min(n);
            }
        }

        answer
    }
}
