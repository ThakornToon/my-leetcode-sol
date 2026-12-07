class Solution {
// DSU
private:
    unordered_map<int, int> parent;

    int find(int x) {
        if (parent.find(x) == parent.end()) {
            parent[x] = x;
        }
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra != rb) {
            parent[ra] = rb;
        }
    }

public:
    // ในแต่ละกลุ่มจะต้องเหลือไว้ 1 ก้อน
    int removeStones(vector<vector<int>>& stones) {
        const int OFFSET = 10001;  // รวม row-col ต้องแยก index ให้ออกจากกัน
        for (const auto& s : stones) {
            unite(s[0], s[1] + OFFSET);
        }
        
        // เอาก้อนหินจากแต่ละกลุ่มมาหนึ่งก้อนเก็บไว้
        unordered_set<int> roots;
        for (auto& s : stones) {
            roots.insert(find(s[0]));
        }

        return stones.size() - roots.size();
    }
};