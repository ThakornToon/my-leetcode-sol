class Solution {
private:
    int count(vector<vector<int>>& grid, bool up) {
        int m = grid.size();
        int n = grid[0].size();

        // dp[r][c] = จำนวนพีระมิด(ความสูง)จุดยอดอยู่ที่ (r, c)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        int total = 0;

        // dp ในแต่ละความสูง -> up ไล่ล่างขึ้นบน, down ไล่บนลงล่าง
        for (int height = 0; height < m; ++height) {
            int r = up ? (m - 1 - height) : height;
            int next_r = up ? (r + 1) : (r - 1);

            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    // สร้างไม่ได้
                    dp[r][c] = 0;
                } else if (height == 0 || c == 0 || c == n - 1) {
                    // Base Case
                    dp[r][c] = 1;
                } else {
                    // ตรวจฐานว่าเราจะสร้างต่อได้สูงสุดเท่าไร
                    int min_sub = min({
                        dp[next_r][c - 1],
                        dp[next_r][c],
                        dp[next_r][c + 1]
                    });
                    dp[r][c] = 1 + min_sub;
                }

                // ต้องสูง >= 2 (นับว่ามีกี่อันที่สูง height โดยมียอดที่ (r, c))
                if (dp[r][c] > 1) {
                    total += dp[r][c] - 1;
                }
            }
        }

        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        return count(grid, true) + count(grid, false);
    }
};