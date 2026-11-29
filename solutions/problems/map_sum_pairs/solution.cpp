class MapSum {
private:
    struct TrieNode {
        TrieNode* children[26] = {nullptr};
        int prefix_sum = 0;  // ผลรวม val จนถึงโหนดปัจจุบัน
    };

    TrieNode* root;
    unordered_map<string, int> mp;

public:
    MapSum() {
        root = new TrieNode();
    }
    
    void insert(string key, int val) {
        int delta = val - mp[key];  // ถ้ามี key เดิมอยู่จะต้องแก้ไขค่าเก่าทั้งฟมดในเส้นทาง prefix 
        mp[key] = val;

        TrieNode* curr = root;
        for (char c : key) {
            int idx = c - 'a';
            if (curr->children[idx] == nullptr) {
                curr->children[idx] = new TrieNode();
            }
            curr = curr->children[idx];
            curr->prefix_sum += delta;  // แก้ไขค่า
        }
    }
    
    int sum(string prefix) {
        TrieNode* curr = root;
        for (char c : prefix) {
            int idx = c - 'a';
            // หา prefix นี้ไม่เจอ
            if (curr->children[idx] == nullptr) {
                return 0;
            }
            curr = curr->children[idx];
        }

        // ผลรวม val ที่ key มี prefix นี้อยู่
        return curr->prefix_sum;
    }
};

/**
 * Your MapSum object will be instantiated and called as such:
 * MapSum* obj = new MapSum();
 * obj->insert(key,val);
 * int param_2 = obj->sum(prefix);
 */