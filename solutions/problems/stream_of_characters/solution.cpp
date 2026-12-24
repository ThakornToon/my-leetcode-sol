class StreamChecker {
private:
    struct TrieNode {
        int next[26];
        bool is_end;

        TrieNode() : is_end(false) {
            std::fill(next, next + 26, -1);
        }
    };

    vector<TrieNode> trie;
    deque<char> stream;
    int max_len = 0;

    // ใส่จากหลังมาหน้า(suffix) เก็บใบน Trie
    void insertReversed(const string& word) {
        int node = 0;
        for (int i = word.size() - 1; i >= 0; --i) {
            int c = word[i] - 'a';

            // สร้างโหนดใหม่(next node) โดยให้ node ปัจจุบันชี้ไป
            if (trie[node].next[c] == -1) {
                trie[node].next[c] = trie.size();
                // สร้าง TrieNode ตัวใหม่และต่อท้ายเข้าไปโดยไม่ต้องสร้างออบเจกต์
                trie.emplace_back();
            }
            node = trie[node].next[c];  // เดินไปยัง node ถัดไป
        }
        trie[node].is_end = true;
    }

public:
    StreamChecker(vector<string>& words) {
        trie.emplace_back(); // root at index 0 
        for (const auto& w : words) {
            max_len = std::max(max_len, (int)w.size());
            insertReversed(w);
        }
    }
    
    // ตรวจว่าเป็น stream ปัจจุบันมี suffix ใน Trie ไหม
    bool query(char letter) {
        stream.push_back(letter);

        // พิจารณาแค่ max_len ตัวล่าสุดก็พอ
        if (stream.size() > max_len) {
            stream.pop_front();
        }

        // ตรวจตามเส้นทางว่าเจอ end ได้ไหม
        int node = 0;
        for (int i = stream.size() - 1; i >= 0; --i) {
            int c = stream[i] - 'a';
            node = trie[node].next[c];
            if (node == -1) {
                return false;
            }
            if (trie[node].is_end) {
                return true;
            }
        }
        return false;
    }
};

/**
 * Your StreamChecker object will be instantiated and called as such:
 * StreamChecker* obj = new StreamChecker(words);
 * bool param_1 = obj->query(letter);
 */