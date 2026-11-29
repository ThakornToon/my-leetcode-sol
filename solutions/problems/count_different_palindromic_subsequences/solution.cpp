class Solution {
public:
    int countPalindromicSubsequences(string s) {
        const long long MOD = 1000000007LL;
        int n = s.size();
        // dp[i][j] = จำนวน Different Palindromic Subsequences ตั้งแต่ i..=j
        vector<vector<long long>> dp(n, vector<long long>(n, 0));

        for (int i = 0; i < n; ++i) {
            dp[i][i] = 1;
        }

        // ค่อยๆพิจารณาความยาวที่เพิ่มขึ้น
        for (int len = 2; len <= n; ++len) {
            // พิจารณาตั้งแต่ i..=j
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;

                // ทุก palindrome ในช่วง s[i+1..j-1] สามารถนำมาครอบด้วย c ... c ได้ ทำให้ได้เพิ่มอีกเท่าตัว (2 * dp[i+1][j-1]) แล้วตรวจสอบตำแหน่ง c ตัวแรกหลัง i (left) และตัวสุดท้ายก่อน j (right)
                if (s[i] == s[j]) {
                    // หา c ... c ที่อยู่ใน s[i+1..j-1] เพื่อลบ palindrome ที่ซ้ำออก
                    int left = i + 1;
                    int right = j - 1;
                    while (left <= right && s[left] != s[i]) ++left;
                    while (left <= right && s[right] != s[i]) --right;

                    if (left > right) {  // หา c ... c ไม่เจอ
                        // +2 จาก c, cc
                        dp[i][j] = (2 * dp[i + 1][j - 1] + 2) % MOD;
                    } else if (left == right) {  // ด้านในมี c ตัวเดียว
                        // +1 จาก cc
                        dp[i][j] = (2 * dp[i + 1][j - 1] + 1) % MOD;
                    } else {  // หา c ... c ภายในเจอ
                        dp[i][j] = (2 * dp[i + 1][j - 1] - dp[left + 1][right - 1]) % MOD;
                        if (dp[i][j] < 0) dp[i][j] += MOD;
                    }
                } else {  
                    // A + B - (A && B)
                    dp[i][j] = (dp[i + 1][j] + dp[i][j - 1] - dp[i + 1][j - 1]) % MOD;
                    if (dp[i][j] < 0) dp[i][j] += MOD;
                }
            }
        }

        return dp[0][n - 1];
    }
};