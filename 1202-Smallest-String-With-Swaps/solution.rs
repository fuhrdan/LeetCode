impl Solution {
    fn find(parent: &mut [usize], mut x: usize) -> usize {
        while parent[x] != x {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        x
    }

    pub fn smallest_string_with_swaps(s: String, pairs: Vec<Vec<i32>>) -> String {
        let n = s.len();
        let mut parent: Vec<usize> = (0..n).collect();
        let mut component_size = vec![1usize; n];

        for pair in pairs {
            let mut a = Self::find(&mut parent, pair[0] as usize);
            let mut b = Self::find(&mut parent, pair[1] as usize);
            if a == b {
                continue;
            }
            if component_size[a] < component_size[b] {
                std::mem::swap(&mut a, &mut b);
            }
            parent[b] = a;
            component_size[a] += component_size[b];
        }

        let mut count = vec![0u32; n * 26];
        for (i, byte) in s.bytes().enumerate() {
            let root = Self::find(&mut parent, i);
            count[root * 26 + (byte - b'a') as usize] += 1;
        }

        let mut answer = vec![b'a'; n];
        for (i, slot) in answer.iter_mut().enumerate() {
            let root = Self::find(&mut parent, i);
            for letter in 0..26 {
                let idx = root * 26 + letter;
                if count[idx] != 0 {
                    *slot = b'a' + letter as u8;
                    count[idx] -= 1;
                    break;
                }
            }
        }
        String::from_utf8(answer).expect("lowercase ASCII input")
    }
}
