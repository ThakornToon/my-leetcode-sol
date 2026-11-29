class Solution {
public:
    // ใช้ Dijkstra's Algorithm หา path ที่ lowest max high
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> best(n, vector<int>(n, INT_MAX));
        best[0][0] = grid[0][0];

        using State = tuple<int, int, int>; // (max_height, r, c)
        priority_queue<State, vector<State>, greater<State>> pq;
        pq.emplace(grid[0][0], 0, 0);

        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        // Dijkstra
        while (!pq.empty()) {
            // ดูเส้นทางที่ต่ำสุดก่อน
            auto [h, r, c] = pq.top();
            pq.pop();

            if (r == n - 1 && c == n - 1) return h;  // เจอจุดหมาย

            // ลองเดินไปทั้งสี่ทิศ
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                    int nh = max(h, grid[nr][nc]);  // ความสูงที่ต้องใช้ขั้นต่ำในการเดินไปต่อ
                    if (nh < best[nr][nc]) {
                        best[nr][nc] = nh;
                        pq.emplace(nh, nr, nc);
                    }
                }
            }
        }

        return -1;
    }
};