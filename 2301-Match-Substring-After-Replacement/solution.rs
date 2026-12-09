impl Solution {
    pub fn match_replacement(s: String, sub: String, mappings: Vec<Vec<char>>) -> bool {
        let mut allowed = [[false; 128]; 128];
        for mapping in mappings {
            allowed[mapping[0] as usize][mapping[1] as usize] = true;
        }

        // All characters in this problem are ASCII letters or digits.
        let text = s.as_bytes();
        let pattern = sub.as_bytes();
        for start in 0..=text.len() - pattern.len() {
            let mut matches = true;
            for j in 0..pattern.len() {
                let from = pattern[j] as usize;
                let to = text[start + j] as usize;
                if from != to && !allowed[from][to] {
                    matches = false;
                    break;
                }
            }
            if matches {
                return true;
            }
        }
        false
    }
}
