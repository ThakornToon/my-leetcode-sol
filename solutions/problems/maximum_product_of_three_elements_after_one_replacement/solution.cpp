class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();

        long long a = nums[0];
        long long b = nums[1];

        long long c = nums[n - 2];
        long long d = nums[n - 1];

        const long long X = 100000LL;

        long long p1 = a * b * X;
        long long p2 = c * d * X;
        long long p3 = a * d * (-X);

        return max({p1, p2, p3});
    }
};