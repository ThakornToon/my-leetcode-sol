use std::collections::VecDeque;

impl Solution {
    pub fn eventual_safe_nodes(graph: Vec<Vec<i32>>) -> Vec<i32> {
        let n = graph.len();

        // คิดย้อนกลับจาก safe node ด้วย reverse graph
        let mut rev_graph: Vec<Vec<usize>> = vec![Vec::new(); n];
        let mut out_degree = vec![0usize; n];

        // เก็บเฉพาะ safe node เพื่อ BFS ย้อนกลับ
        let mut q = VecDeque::new();

        for (u, neighbors) in graph.iter().enumerate() {
            out_degree[u] = neighbors.len();
            if out_degree[u] == 0 {
                q.push_back(u);
            }
            for &v in neighbors {
                rev_graph[v as usize].push(u);
            }
        }

        // เริ่มคิดจาก out deg = 0 ย้อนกลับ
        let mut safe = vec![false; n];
        while let Some(v) = q.pop_front() {
            safe[v] = true;
            for &u in &rev_graph[v] {
                out_degree[u] -= 1;
                if out_degree[u] == 0 {
                    q.push_back(u);
                }
            }
        }

        // เรียงคำตอบน้อยไปมาก
        let mut ans = Vec::new();
        for (i, &is_s) in safe.iter().enumerate() {
            if is_s {
                ans.push(i as i32);
            }
        }
        ans
    }
}