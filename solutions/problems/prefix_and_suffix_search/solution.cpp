class WordFilter {
private:
    // suffix + '{' + prefix
    // suffix ต้องแยกกรณี แต่ prefix ใช้แค่ขาเดียวร่วมกันได้
    struct TrieNode {
        TrieNode* children[27] = {nullptr}; // 'a'-'z' (0..25) และ '{' (26)
        int idx = -1;  // เก็บ idx ที่ใหญ่สุดที่มี suffix prefix นี้
    };

    TrieNode* root;

    int charToIdx(char c) {
        return c == '{' ? 26 : (c - 'a');
    }
public:
    WordFilter(vector<string>& words) {
        root = new TrieNode();
        int n = words.size();

        for (int idx = 0; idx < n; ++idx) {
            const string& w = words[idx];
            int len = w.size();

            // suffix + '{' + prefix ทุกแบบ
            for (int start = 0; start <= len; ++start) {
                string combined = w.substr(start) + "{" + w;  // จะอาใส่ใน Tire
                TrieNode* curr = root;
                curr->idx = idx;
                for (char c : combined) {
                    int ci = charToIdx(c);
                    if (curr->children[ci] == nullptr) {
                        curr->children[ci] = new TrieNode();
                    }
                    curr = curr->children[ci];
                    curr->idx = idx;  // idx ใหม่ที่ใหญ่กว่าจะทับค่าเก่า
                }
            }
        }
    }
    
    int f(string pref, string suff) {
        string query = suff + "{" + pref;  // หา idx ใน Tire
        TrieNode* curr = root;
        for (char c : query) {
            int ci = charToIdx(c);
            if (curr->children[ci] == nullptr) {
                return -1;
            }
            curr = curr->children[ci];
        }
        return curr->idx;
    }
};

/**
 * Your WordFilter object will be instantiated and called as such:
 * WordFilter* obj = new WordFilter(words);
 * int param_1 = obj->f(pref,suff);
 */