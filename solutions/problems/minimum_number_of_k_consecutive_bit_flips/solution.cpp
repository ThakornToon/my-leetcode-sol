class Solution {
public:
    int minKBitFlips(vector<int>& nums, int k) {
        int n = nums.size();
        int ans = 0;
        vector<int> flip_start(n, 0);
        int r_window = -1;
        int cnt_in_window = 0;

        for (int i = 0; i < n; ++i) {
            if (i - k >= 0 && flip_start[i - k] == 1) {
                cnt_in_window--;
            }

            if (i <= r_window) {
                if (nums[i] == 0 && cnt_in_window % 2 == 0) {
                    ans++;
                    r_window = i + k - 1;
                    cnt_in_window++;
                    flip_start[i] = 1;
                } else if (nums[i] == 1 && cnt_in_window % 2 != 0) {
                    ans++;
                    r_window = i + k - 1;
                    cnt_in_window++;
                    flip_start[i] = 1;
                }
            } else {
                if (nums[i] == 0) {
                    ans++;
                    r_window = i + k - 1;
                    cnt_in_window++;
                    flip_start[i] = 1;
                }
            }
            
        }

        return (r_window >= n) ? -1 : ans;
    }
};