class Solution {
private:
    struct TrieNode {
        TrieNode* children[26] = {nullptr};
    };

public:
    int minimumLengthEncoding(vector<string>& words) {
        // sort ความยาวมากไปน้อยจะช่วยให้เราไม่ต้องตรวจกรณีเช่น me มาก่อนเจอ time
        sort(words.begin(), words.end(), [](const std::string& a, const std::string& b) {
            return a.size() > b.size();
        });

        TrieNode* root = new TrieNode();
        int total_length = 0;

        // ใส่ตัวอักษรทีละตัว
        for (const string& w : words) {
            TrieNode* curr = root;
            bool is_new_branch = false;

            // เก็บ suffix
            for (int i = w.size() - 1; i >= 0; --i) {
                int idx = w[i] - 'a';
                if (curr->children[idx] == nullptr) {
                    curr->children[idx] = new TrieNode();
                    is_new_branch = true;
                }
                curr = curr->children[idx];
            }

            // ถ้า suffix ไม่เจอให้เพิ่มความยาวสตริง
            if (is_new_branch) {
                total_length += w.size() + 1;
            }
        }

        return total_length;
    }
};