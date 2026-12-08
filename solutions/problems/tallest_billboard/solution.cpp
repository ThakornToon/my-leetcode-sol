class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
        // dp[diff] = max height ของขาซ้ายเมื่อผลต่าง (left - right) == diff ให้ขาซ้ายสูงกว่าก่อนเสมอ
        unordered_map<int, int> dp;
        dp[0] = 0;


        for (int x : rods) {
            auto cur = dp;
            for (const auto& [diff, left_h] : cur) {
                // เอาขา x มาต่อทางซ้าย 
                int new_diff_left = diff + x;
                dp[new_diff_left] = max(dp[new_diff_left], left_h + x);

                // เอาขา x มาต่อทางขวา ถ้าขาขวาสูงกว่าซ้ายให้สลับซ้ายขวา
                int new_diff_right = abs(diff - x);
                int base_left = (x > diff) ? (left_h + (x - diff)) : left_h;
                dp[new_diff_right] = max(dp[new_diff_right], base_left);

                // ไม่ใช้ขา x ก็ไม่มีเปลี่ยนแปลง(ค่าเก่าอยู่ใน map อยู่แล้ว)
            }
        }

        return dp[0];
    }
};