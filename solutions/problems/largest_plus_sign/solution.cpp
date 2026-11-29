class Solution {
public:
    int orderOfLargestPlusSign(int n, vector<vector<int>>& mines) {
        vector<vector<int>> grid(n, vector<int>(n, 1)); 
        for (const auto& m : mines) {
            grid[m[0]][m[1]] = 0;
        }

        // dp[r][c] = ขนาดเลข 1 ที่ต่อเนื่องเมื่อพิจารณาแค่สองด้าน (บน-ล่าง, ซ้าย-ขวา)
        vector<vector<int>> dp(n, vector<int>(n, n));

        // DP นับจำนวนเลข 1 ติดต่อกัน หากเจอ 0 ให้รีเซ็ต

        // DP1
        for (int r = 0; r < n; ++r) {
            int count = 0;
            // ซ้ายไปขวา
            for (int c = 0; c < n; ++c) {
                count = grid[r][c] ? count + 1 : 0;
                dp[r][c] = min(dp[r][c], count);
            }
            // ขวาไปซ้าย
            count = 0;
            for (int c = n - 1; c >= 0; --c) {
                count = grid[r][c] ? count + 1 : 0;
                dp[r][c] = min(dp[r][c], count);
            }
        }

        // DP2
        for (int c = 0; c < n; ++c) {
            int count = 0;
            // บนลงล่าง
            for (int r = 0; r < n; ++r) {
                count = grid[r][c] ? count + 1 : 0;
                dp[r][c] = min(dp[r][c], count);
            }
            // ล่างขึ้นบน
            count = 0;
            for (int r = n - 1; r >= 0; --r) {
                count = grid[r][c] ? count + 1 : 0;
                dp[r][c] = min(dp[r][c], count);
            }
        }

        // เมื่อคำนวณจากทั้งสี่ทิศจะได้ขนาด '+' ที่ใหญ่ที่สุด ณ จุดศูนย์กลางต่างๆ
        int ans = 0;
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                ans = max(ans, dp[r][c]);
            }
        }
        return ans;
    }
};