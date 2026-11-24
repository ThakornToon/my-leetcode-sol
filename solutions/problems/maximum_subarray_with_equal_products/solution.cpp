class Solution {
private:
    // ครน
    long long gcd_ll(long long a, long long b) {
        while (b != 0) {
            long long t = b;
            b = a % b;
            a = t;
        }
        return a;
    }

    // หรม
    long long lcm_ll(long long a, long long b) {
        return (a / gcd_ll(a, b)) * b;
    }

public:
    int maxLength(vector<int>& nums) {
        int n = nums.size();
        long long max_val = 0;
        long long overall_lcm = 1;

        for (int x : nums) {
            max_val = max(max_val, (long long)x);
            overall_lcm = lcm_ll(overall_lcm, (long long)x);
        }

        long long max_bound = overall_lcm * max_val;  // เพดานสูงสุดของ lcm * gcd 
        int ans = 0;

        // พิจารณา subarray i..=j
        for (int i = 0; i < n; ++i) {
            long long prod = 1;
            long long g = 0;
            long long l = 1;

            for (int j = i; j < n; ++j) {
                long long x = nums[j];
                if (prod > max_bound / x) {
                    break;
                }
                prod *= x;
                g = (g == 0) ? x : gcd_ll(g, x);
                l = lcm_ll(l, x);

                if (prod == l * g) {
                    ans = max(ans, j - i + 1);
                }
            }
        }

        return ans;
    }
};