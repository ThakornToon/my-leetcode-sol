class Solution {
private:
    const uint64_t BASE = 1000003ULL;
    const uint64_t MOD  = 1000000007ULL;

    bool hasUnique(const vector<int>& nums, int len,
                   const vector<uint64_t>& pow1) {
        int n = nums.size();
        if (len <= 0 || len > n) return false;

        uint64_t h = 0;
        for (int i = 0; i < len; ++i) {
            h = (h * BASE + static_cast<uint64_t>(nums[i])) % MOD;
        }

        unordered_map<uint64_t, int> freq;
        freq.reserve(n - len + 1);
        freq[h]++;

        uint64_t p = pow1[len - 1];
        // เลื่อน window พิจารณา i..i+len
        for (int i = len; i < n; ++i) {
            uint64_t out_val = static_cast<uint64_t>(nums[i - len]);
            uint64_t in_val  = static_cast<uint64_t>(nums[i]);

            h = (h + MOD - (out_val * p) % MOD) % MOD;
            h = (h * BASE + in_val) % MOD;
            freq[h]++;
        }

        for (const auto& kv : freq) {
            if (kv.second == 1) return true;
        }
        return false;
    }

public:
    int smallestUniqueSubarray(vector<int>& nums) {
        // หากมี Subarray ที่ไม่ซ้ำกันที่ความยาว L แสดงว่าที่ความยาวใด ๆ ที่ มากกว่า L ก็จะมี Subarray ที่ไม่ซ้ำกันเช่นกัน (เพราะแค่ขยาย Subarray ที่ไม่ซ้ำนั้นออกไป)

        int n = nums.size();
        vector<uint64_t> pow1(n + 1, 1);
        for (int i = 1; i <= n; ++i) {
            pow1[i] = (pow1[i - 1] * BASE) % MOD;
        }

        int lo = 1, hi = n, ans = n;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (hasUnique(nums, mid, pow1)) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return ans;
    }
};