class DSU {
private:
    vector<int> parent;
    vector<int> rank;

public:
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) {
            parent[ra] = rb;
        } else if (rank[ra] > rank[rb]) {
            parent[rb] = ra;
        } else {
            parent[rb] = ra;
            rank[ra]++;
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> groups;  // {root parent, all member idx}
        for (int i = 0; i < n; ++i) {
            groups[dsu.find(i)].push_back(i);
        }

        string res = s;
        // จัดการสลับตัวอักษรที่ละกลุ่ม
        for (const auto& kv : groups) {
            const vector<int>& indices = kv.second;
            string chars;
            chars.reserve(indices.size());
            for (int idx : indices) {
                chars.push_back(s[idx]);
            }
            sort(chars.begin(), chars.end());  // เรียงน้อยไปมากตามตัวอักษร

            // สลับภายในกลุ่มโดยให้ index น้อยเก็บตัวอักษรมาก
            for (size_t k = 0; k < indices.size(); ++k) {
                res[indices[k]] = chars[k];
            }
        }

        return res;
    }
};