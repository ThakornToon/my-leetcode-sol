use std::collections::HashMap;

impl Solution {
    pub fn remove_stones(stones: Vec<Vec<i32>>) -> i32 {
        let n = stones.len();
        let mut by_row: HashMap<i32, Vec<usize>> = HashMap::new();
        let mut by_col: HashMap<i32, Vec<usize>> = HashMap::new();

        // เก็บว่า row, col นั้นมี index stones ไหนบ้าง
        for (i, s) in stones.iter().enumerate() {
            by_row.entry(s[0]).or_default().push(i);
            by_col.entry(s[1]).or_default().push(i);
        }

        let mut visited = vec![false; n];
        let mut components = 0;

        // dfs ทุกโหนดเพื่อนับจำนวนกลุ่ม
        for i in 0..n {
            if !visited[i] {
                components += 1;
                Self::dfs(i, &stones, &by_row, &by_col, &mut visited);
            }
        }

        (n - components) as i32
    }

    fn dfs(
        u: usize,
        stones: &Vec<Vec<i32>>,
        by_row: &HashMap<i32, Vec<usize>>,
        by_col: &HashMap<i32, Vec<usize>>,
        visited: &mut Vec<bool>,
    ) {
        visited[u] = true;
        let r = stones[u][0];
        let c = stones[u][1];

        // ไล่ dfs ตาม row, col เดียวกัน

        if let Some(row_stones) = by_row.get(&r) {
            for &v in row_stones {
                if !visited[v] {
                    Self::dfs(v, stones, by_row, by_col, visited);
                }
            }
        }

        if let Some(col_stones) = by_col.get(&c) {
            for &v in col_stones {
                if !visited[v] {
                    Self::dfs(v, stones, by_row, by_col, visited);
                }
            }
        }
    }
}