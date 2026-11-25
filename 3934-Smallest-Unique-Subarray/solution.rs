impl Solution {
    pub fn smallest_unique_subarray(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        if n == 1 {
            return 1;
        }
        let maximum = *nums.iter().max().unwrap() as usize;
        let mut sa: Vec<usize> = (0..n).collect();
        let mut buffer = vec![0usize; n];
        let mut ranks: Vec<usize> = nums.iter().map(|&x| x as usize).collect();
        let mut next_ranks = vec![0usize; n];
        let mut count = vec![0usize; maximum.max(n) + 2];
        let mut classes = maximum; // Rank zero means past the end.

        let mut width = 1usize;
        while width < n {
            // Stable counting sort on the second part of each rank pair.
            count[..=classes].fill(0);
            for &at in &sa {
                let key = if at + width < n { ranks[at + width] } else { 0 };
                count[key] += 1;
            }
            let mut sum = 0usize;
            for slot in &mut count[..=classes] {
                let frequency = *slot;
                *slot = sum;
                sum += frequency;
            }
            for &at in &sa {
                let key = if at + width < n { ranks[at + width] } else { 0 };
                buffer[count[key]] = at;
                count[key] += 1;
            }

            // Stable counting sort on the first part of each rank pair.
            count[..=classes].fill(0);
            for &at in &buffer {
                count[ranks[at]] += 1;
            }
            sum = 0;
            for slot in &mut count[..=classes] {
                let frequency = *slot;
                *slot = sum;
                sum += frequency;
            }
            for &at in &buffer {
                sa[count[ranks[at]]] = at;
                count[ranks[at]] += 1;
            }

            let mut distinct = 1usize;
            next_ranks[sa[0]] = distinct;
            for i in 1..n {
                let a = sa[i - 1];
                let b = sa[i];
                let second_a = if a + width < n { ranks[a + width] } else { 0 };
                let second_b = if b + width < n { ranks[b + width] } else { 0 };
                if ranks[a] != ranks[b] || second_a != second_b {
                    distinct += 1;
                }
                next_ranks[b] = distinct;
            }
            std::mem::swap(&mut ranks, &mut next_ranks);
            classes = distinct;
            if classes == n {
                break;
            }
            width *= 2;
        }

        let mut inverse = vec![0usize; n];
        let mut lcp = vec![0usize; n];
        for r in 0..n {
            inverse[sa[r]] = r;
        }
        let mut matched = 0usize;
        for i in 0..n {
            let r = inverse[i];
            if r == 0 {
                matched = 0;
                continue;
            }
            let j = sa[r - 1];
            while i + matched < n && j + matched < n
                && nums[i + matched] == nums[j + matched]
            {
                matched += 1;
            }
            lcp[r] = matched;
            matched = matched.saturating_sub(1);
        }

        let mut answer = n;
        for r in 0..n {
            let mut longest_shared = lcp[r];
            if r + 1 < n {
                longest_shared = longest_shared.max(lcp[r + 1]);
            }
            let needed = longest_shared + 1;
            if needed <= n - sa[r] {
                answer = answer.min(needed);
            }
        }
        answer as i32
    }
}
