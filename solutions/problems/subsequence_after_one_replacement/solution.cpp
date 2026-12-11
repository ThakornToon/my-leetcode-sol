class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        // ตรวจสอบกรณีไม่เปลี่ยนเลย
        int si = 0;
        for (int ti = 0; ti < m && si < n; ++ti) {
            if (s[si] == t[ti]) {
                ++si;
            }
        }
        if (si == n) {
            return true;
        }

        // prefix[k]: index น้อยที่สุดใน t (0..=idx) ที่ s[0..=k-1] จับคู่จบ
        vector<int> prefix(n + 1, m);
        prefix[0] = -1;
        int tIdx = 0;
        for (int k = 1; k <= n; ++k) {
            while (tIdx < m && t[tIdx] != s[k - 1]) {
                ++tIdx;
            }
            if (tIdx < m) {
                prefix[k] = tIdx;
                ++tIdx;
            } else {
                break;
            }
        }

        // suffix[k]: index มากที่สุดใน t (idx..=m-1) ที่ s[k..=n-1] เริ่มจับคู่
        vector<int> suffix(n + 1, -1);
        suffix[n] = m;
        tIdx = m - 1;
        for (int k = n - 1; k >= 0; --k) {
            while (tIdx >= 0 && t[tIdx] != s[k]) {
                --tIdx;
            }
            if (tIdx >= 0) {
                suffix[k] = tIdx;
                --tIdx;
            } else {
                break;
            }
        }

        // พิจารณาการเปลี่ยนตัวอักษรที่ i ว่าเป็นไปได้ไหม
        for (int i = 0; i < n; ++i) {
            int l = prefix[i];
            int r = suffix[i + 1];
            if (l < m && r >= 0 && r - l >= 2) {
                return true;
            }
        }

        return false;
    }
};