use std::collections::VecDeque;

impl Solution {
    pub fn loud_and_rich(richer: Vec<Vec<i32>>, quiet: Vec<i32>) -> Vec<i32> {
        let n = quiet.len();
        let mut adj: Vec<Vec<usize>> = vec![Vec::new(); n];
        let mut in_degree: Vec<usize> = vec![0; n];

        // สร้างกราฟ Richer -> Less Rich
        for r in richer {
            let rich_person = r[0] as usize;
            let poor_person = r[1] as usize;
            adj[rich_person].push(poor_person);
            in_degree[poor_person] += 1;  // นับจำนวนคนที่รวยกว่า poor_person
        }

        let mut ans: Vec<usize> = (0..n).collect();
        let mut queue: VecDeque<usize> = VecDeque::new();

        // เราจะเริ่มที่ in deg = 0 คนที่รวยที่สุด
        for i in 0..n {
            if in_degree[i] == 0 {
                queue.push_back(i);
            }
        }

        // BFS ไล่จากคนรวยสุดลงมา
        while let Some(u) = queue.pop_front() {
            // ไล่ดูว่า Less Rich จะได้ quiet ดีขึ้นไหมจากโหนดปัจจุบัน
            for &v in &adj[u] {
                // u richer than v check update quiet
                if quiet[ans[u]] < quiet[ans[v]] {
                    ans[v] = ans[u];
                }

                in_degree[v] -= 1;

                // เมื่อพิจารณาคนที่รวยกว่าครบหมดเราสามารถนำคนนี้มาคิดต่อ(รวยสุดจากคนที่เหลือที่ in deg > 0)
                if in_degree[v] == 0 {
                    queue.push_back(v);
                }
            }
        }

        ans.into_iter().map(|x| x as i32).collect()
    }
}