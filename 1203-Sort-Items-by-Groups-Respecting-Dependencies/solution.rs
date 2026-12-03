use std::collections::VecDeque;

impl Solution {
    fn topological_order(graph: &[Vec<usize>], degrees: &[usize]) -> Option<Vec<usize>> {
        let mut indegree = degrees.to_vec();
        let mut queue = VecDeque::new();
        for (node, &count) in indegree.iter().enumerate() {
            if count == 0 { queue.push_back(node); }
        }

        let mut order = Vec::with_capacity(graph.len());
        while let Some(node) = queue.pop_front() {
            order.push(node);
            for &next in &graph[node] {
                indegree[next] -= 1;
                if indegree[next] == 0 { queue.push_back(next); }
            }
        }
        if order.len() == graph.len() { Some(order) } else { None }
    }

    pub fn sort_items(n: i32, m: i32, group: Vec<i32>,
                      before_items: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut group_count = m as usize;
        let mut owner = group;
        for g in owner.iter_mut() {
            if *g == -1 {
                *g = group_count as i32;
                group_count += 1;
            }
        }

        let mut item_graph = vec![Vec::new(); n];
        let mut group_graph = vec![Vec::new(); group_count];
        let mut item_degree = vec![0usize; n];
        let mut group_degree = vec![0usize; group_count];

        for (v, previous) in before_items.iter().enumerate() {
            for &u in previous {
                let u = u as usize;
                item_graph[u].push(v);
                item_degree[v] += 1;
                let source = owner[u] as usize;
                let target = owner[v] as usize;
                if source != target {
                    group_graph[source].push(target);
                    group_degree[target] += 1;
                }
            }
        }

        let group_order = match Self::topological_order(&group_graph, &group_degree) {
            Some(order) => order,
            None => return Vec::new(),
        };
        let item_order = match Self::topological_order(&item_graph, &item_degree) {
            Some(order) => order,
            None => return Vec::new(),
        };

        let mut bucket = vec![Vec::<i32>::new(); group_count];
        for item in item_order {
            bucket[owner[item] as usize].push(item as i32);
        }
        let mut answer = Vec::with_capacity(n);
        for g in group_order {
            answer.extend(bucket[g].iter().copied());
        }
        answer
    }
}
