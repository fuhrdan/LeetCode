impl Solution {
    fn find_root(parent: &mut [usize], mut x: usize) -> usize {
        while parent[x] != x {
            parent[x] = parent[parent[x]]; // Path compression by halving.
            x = parent[x];
        }
        x
    }

    pub fn friend_requests(
        n: i32,
        restrictions: Vec<Vec<i32>>,
        requests: Vec<Vec<i32>>,
    ) -> Vec<bool> {
        let n = n as usize;
        let mut parent: Vec<usize> = (0..n).collect();
        let mut sizes = vec![1usize; n];
        let mut result = Vec::with_capacity(requests.len());

        for request in requests {
            let mut root_u = Self::find_root(&mut parent, request[0] as usize);
            let mut root_v = Self::find_root(&mut parent, request[1] as usize);
            if root_u == root_v {
                result.push(true);
                continue;
            }

            let mut allowed = true;
            for restriction in &restrictions {
                let root_x = Self::find_root(&mut parent, restriction[0] as usize);
                let root_y = Self::find_root(&mut parent, restriction[1] as usize);
                if (root_x == root_u && root_y == root_v)
                    || (root_x == root_v && root_y == root_u)
                {
                    allowed = false;
                    break;
                }
            }

            result.push(allowed);
            if allowed {
                if sizes[root_u] < sizes[root_v] {
                    std::mem::swap(&mut root_u, &mut root_v);
                }
                parent[root_v] = root_u;
                sizes[root_u] += sizes[root_v];
            }
        }
        result
    }
}
