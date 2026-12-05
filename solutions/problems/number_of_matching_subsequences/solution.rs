struct TrieNode {
    children: [Option<Box<TrieNode>>; 26],
    end_count: i32,
}

impl TrieNode {
    fn new() -> Self {
        TrieNode {
            children: std::array::from_fn(|_| None),
            end_count: 0,
        }
    }
}

impl Solution {
    pub fn num_matching_subseq(s: String, words: Vec<String>) -> i32 {
        let mut root = TrieNode::new();

        // ใส่ word ลง Trie
        for w in &words {
            let mut curr = &mut root;
            for &b in w.as_bytes() {
                let idx = (b - b'a') as usize;
                curr = curr.children[idx].get_or_insert_with(|| Box::new(TrieNode::new()));
            }
            curr.end_count += 1;  // จบคำ ณ Node นั้นๆ
        }

        let s_bytes = s.as_bytes();
        let m = s_bytes.len();
        // next_pos[idx][c] = ดัชนี(pos)ที่น้อยที่สุด >= idx ที่ s[pos] == 'a' + c (ถ้าไม่มีให้เป็น -1)
        let mut next_pos = vec![[-1isize; 26]; m + 1];  // next_pos[m+1][26]

        // ไล่จากหลังมาหน้า
        for i in (0..m).rev() {
            next_pos[i] = next_pos[i + 1];
            next_pos[i][(s_bytes[i] - b'a') as usize] = i as isize;
        }

        // dfs ไปทุกเส้นทางใน Trie
        fn dfs(node: &TrieNode, pos: usize, m: usize, next_pos: &[[isize; 26]], ans: &mut i32) {
            *ans += node.end_count;  // มาถึง word ที่จบโหนดปัจจุบันซึ่งสามารถได้จาก s
            if pos >= m {  // เดินไปต่อไม่ได้จบ s แล้ว
                return;
            }

            // ตัวอักษรถัดไปใน Trie
            for c in 0..26 {
                if let Some(child) = &node.children[c] {
                    let nxt = next_pos[pos][c];  // check หาตำแหน่งตัวอักษรถัดไปใน s
                    if nxt != -1 {
                        // เดินต่อตาม Trie ด้วย s 
                        dfs(child, (nxt as usize) + 1, m, next_pos, ans);
                    }
                }
            }
        }

        let mut ans = 0;
        dfs(&root, 0, m, &next_pos, &mut ans);
        ans
    }
}