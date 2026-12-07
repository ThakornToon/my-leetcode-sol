class Solution {
private:
    // คำนวณตำแหน่ง 1D->2D
    pair<int, int> getCoord(int num, int n) const {
        int zero_idx = num - 1;  // ปรับให้เริ่มที่ 0
        int row_from_bottom = zero_idx / n;  // ตำแหน่งแถว(เริ่มนับจากล่างสุด)
        int r = n - 1 - row_from_bottom;  // ตำแหน่งแถวจริงๆ
        int col_offset = zero_idx % n;  // เศษ col
        int c = (row_from_bottom % 2 == 0) ? col_offset : (n - 1 - col_offset);  // ตำแหน่งคอลัมน์จริง ขึ้นกับว่าต้องกลับด้านไหม
        return {r, c};
    }

public:
    int snakesAndLadders(vector<vector<int>>& board) {
        /*
            ใช้ Dynamic Programming แบบไล่ดัชนีจาก 1 ไป n^2 ตรงๆ ไม่ได้ 
            เพราะารเคลื่อนที่ไม่ได้เป็นลำดับทางเดียว และมีโอกาสย้อนกลับไปเลขช่องที่น้อยกว่าเดิม
            งูพาถอยหลัง, เกิด Cycles ได้, การข้ามระยะไม่สม่ำเสมอ
        */
        int n = board.size();
        int target = n * n;  // จุดหมาย 1D

        vector<bool> visited(target + 1, false);  // แผ่ตำแหน่งเป็น 1D
        queue<pair<int, int>> q;  // (1D pos, moves)

        visited[1] = true;
        q.push({1, 0});

        // BFS
        while (!q.empty()) {
            auto [curr, moves] = q.front();
            q.pop();

            if (curr == target) {
                return moves;
            }

            // ลองเดิน 1-6
            for (int dice = 1; dice <= 6 && curr + dice <= target; ++dice) {
                int next = curr + dice;
                auto [r, c] = getCoord(next, n);

                // กรณีเจอบันไดหรืองู
                if (board[r][c] != -1) {
                    next = board[r][c];
                }

                // ไม่เดินวน
                if (!visited[next]) {
                    visited[next] = true;
                    q.push({next, moves + 1});
                }
            }
        }

        return -1;
    }
};