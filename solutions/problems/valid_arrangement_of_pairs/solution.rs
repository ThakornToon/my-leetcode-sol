use std::collections::HashMap;

impl Solution {
    pub fn valid_arrangement(pairs: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let mut adj: HashMap<i32, Vec<i32>> = HashMap::with_capacity(pairs.len() * 2);
        let mut deg: HashMap<i32, i32> = HashMap::with_capacity(pairs.len() * 2);

        for p in &pairs {
            let (u, v) = (p[0], p[1]);
            adj.entry(u).or_default().push(v);
            *deg.entry(u).or_insert(0) += 1;  // out u
            *deg.entry(v).or_insert(0) -= 1;  // in v
        }

        let mut start = pairs[0][0];
        for (&node, &d) in &deg {
            if d == 1 {
                start = node;
                break;
            }
        }

        let mut stack: Vec<(i32, Option<(i32, i32)>)> = Vec::with_capacity(pairs.len() + 1);
        stack.push((start, None));

        let mut ans: Vec<Vec<i32>> = Vec::with_capacity(pairs.len());

        while let Some(&(u, _)) = stack.last() {  // top
            let next_v = adj.get_mut(&u).and_then(|neighbors| neighbors.pop());  
            if let Some(v) = next_v {  // เดิน u->v พิจารณา v ต่อ
                stack.push((v, Some((u, v))));
            } else if let Some((_, Some((pu, pv)))) = stack.pop() {  // เจอทางตัน
                ans.push(vec![pu, pv]);
            } else {
                stack.pop();
            }
        }

        ans.reverse();
        ans
    }
}