impl Solution {
    pub fn can_make_subsequence(s: String, t: String) -> bool {
        let sb = s.as_bytes();
        let tb = t.as_bytes();
        let m = tb.len();

        // next_pos[i][char] = ตำแหน่งตัวอักษร char ที่จะพบตัวแรกในช่วง i..m
        let mut next_pos = vec![[m; 26]; m + 1];
        for idx in (0..m).rev() {
            next_pos[idx] = next_pos[idx + 1];
            next_pos[idx][(tb[idx] - b'a') as usize] = idx;
        }

        // dp[i][used] คือ ตำแหน่งที่น้อยที่สุดใน t (ค่าอยู่ในช่วง 0..m โดยที่ m แปลว่าจับคู่ไม่สำเร็จ) หลังจากจับคู่ s[0..i-1] เสร็จแล้วด้วยสถานะ used
        let mut cur0 = 0usize;
        let mut cur1 = m + 1;

        // จับคู่ตัวอักษร s ทีละตัว
        for &ch in sb {
            let mut nxt0 = m + 1;  // ไม่เปลี่ยน
            let mut nxt1 = m + 1;  // เปลี่ยน
            let c = (ch - b'a') as usize;  // ตัวอักษรปัจจุบัน

            // ตำแหน่งที่ต้องจับคู่ต่อจาก cur0, cur1
            if cur0 < m {
                let j0 = next_pos[cur0][c];
                if j0 < m {  // ถ้าหาเจอ
                    nxt0 = nxt0.min(j0 + 1);  // ไม่เปลี่ยนตัวอักษร
                }
                nxt1 = nxt1.min(cur0 + 1);  // กรณีเปลี่ยนตัวอักษรปัจจุบัน
            }

            if cur1 < m {
                let j1 = next_pos[cur1][c];
                if j1 < m {  // ถ้าหาเจอ
                    nxt1 = nxt1.min(j1 + 1);
                }
            }

            cur0 = nxt0;
            cur1 = nxt1;
        }

        cur0 <= m || cur1 <= m
    }
}