class DSU {
private:
    vector<int> parent;

public:
    DSU(int n) : parent(n) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    // รวมกลุ่มโดยให้ ra เป็น parent ของ rb
    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra != rb) {
            parent[rb] = ra;
        }
    }
};

class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        DSU dsu(n);
        unordered_map<string, int> email_to_id;  // {email, idx_user}

        // ดูทีละ account
        for (int i = 0; i < n; ++i) {  // มอง idx i เป็นโหนดใน DSU ชี้หาตัวเองตอนเริ่มต้น
            // ไล่ดู email ของ account เพื่อจัดกลุ่ม
            for (size_t j = 1; j < accounts[i].size(); ++j) {
                string& email = accounts[i][j];
                auto it = email_to_id.find(email);
                if (it == email_to_id.end()) {
                    email_to_id[email] = i;
                } else {
                    // กรณีหนึ่งในอีเมลเราเคยเห็นมาก่อน หมายความว่าสองคนนี้คือคนเดียวกันให้รวม idx ทั้งสอง
                    dsu.unite(i, it->second);
                }
            }
        }

        // รวมกลุ่ม email ของแต่ละ idx จาก DSU
        unordered_map<int, vector<string>> groups;  // เก็บ {parent idx, all email}
        for (const auto& kv : email_to_id) {
            int root = dsu.find(kv.second);
            groups[root].push_back(kv.first);
        }

        // เก็บคำตอบ
        vector<vector<string>> res;
        res.reserve(groups.size());
        for (auto& kv : groups) {
            int root = kv.first;
            vector<string>& emails = kv.second;
            sort(emails.begin(), emails.end());

            vector<string> merged;
            merged.reserve(emails.size() + 1);
            merged.push_back(accounts[root][0]);
            for (auto& e : emails) {
                merged.push_back(std::move(e));
            }
            res.push_back(std::move(merged));
        }

        return res;
    }
};