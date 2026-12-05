class Solution {
public:
    int numMatchingSubseq(string s, vector<string>& words) {
        // เก็บคู่ (word_index, char_index) ที่กำลังรอตัวอักษร 'a'..'z'
        vector<vector<pair<int, int>>> buckets(26);
        int n = words.size();

        // ตัวอักษรตัวแรกของแต่ละ words[i] ใส่ในแต่ละ bucket จัดเป็นกลุ่มไว้
        for (int i = 0; i < n; ++i) {
            buckets[words[i][0] - 'a'].emplace_back(i, 0);
        }

        int ans = 0;
        for (char c : s) {
            int b_idx = c - 'a';  // ตัวปักษรปัจจุบัน
            vector<pair<int, int>> waiting;
            waiting.swap(buckets[b_idx]);  // เอา bucket ของตัวอักษรที่เจอมาเพื่อที่จะใช้เดินหาตัวอักษรตัวถัดไป

            // พบตัวปัจจุบัน ตรวจว่าจบคำหรือต้องใส่ bucket ใหม่เพื่อหาต่อไหม
            for (auto [w_idx, c_idx] : waiting) {
                ++c_idx;  // idx ตัวอักษรถัดไปใน word
                if (c_idx == words[w_idx].size()) {
                    ++ans;
                } else {
                    buckets[words[w_idx][c_idx] - 'a'].emplace_back(w_idx, c_idx);
                }
            }
        }

        return ans;
    }
};