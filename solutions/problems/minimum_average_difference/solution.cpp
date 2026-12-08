class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total_sum = 0;
        for (int x : nums) {
            total_sum += x;
        }

        long long left_sum = 0;
        long long min_diff = INT_MAX;
        int ans = 0;

        for (int i = 0; i < n; ++i) {
            left_sum += nums[i];
            long long left_avg = left_sum / (i + 1);

            long long right_avg = 0;
            if (i < n - 1) {
                long long right_sum = total_sum - left_sum;
                right_avg = right_sum / (n - i - 1);
            }

            long long diff = std::llabs(left_avg - right_avg);
            if (diff < min_diff) {
                min_diff = diff;
                ans = i;
            }
        }

        return ans;
    }
};