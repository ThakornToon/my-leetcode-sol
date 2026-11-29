// Union-Find
class DSU {
private:
    vector<int> parent;
    vector<int> rank;

public:
    DSU(int n) : parent(n), rank(n, 0) {
        std::iota(parent.begin(), parent.end(), 0);  // เติมค่าตัวเลขเพิ่มขึ้นทีละ 1
    }

    // หา root parent
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    // เชื่อมสองกลุ่มเข้าด้วยกัน
    void unite(int a, int b) {
        // จะเอาหัวหน้ากลุ่มของฝั่งหนึ่งไปชี้หาหัวหน้ากลุ่มของอีกฝั่งหนึ่ง ทำให้สมาชิกทั้งหมดของทั้งสองกลุ่มเชื่อมเป็นต้นไม้เดียวกัน
        a = find(a);
        b = find(b);
        if (a == b) return;
        // เอาต้นไม้เตี้ย (b) ไปต่อไว้ใต้โหนดของต้นไม้สูง (a) ความสูงรวมของต้นไม้ใหม่จะเท่ากับความสูงของ a เหมือนเดิม
        if (rank[a] < rank[b]) std::swap(a, b);
        parent[b] = a;
        if (rank[a] == rank[b]) rank[a]++;
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool> ans;
        ans.reserve(requests.size());

        // สร้างความสัมพันธ์ทีละ req
        for (const auto& req : requests) {
            int rx = dsu.find(req[0]);
            int ry = dsu.find(req[1]);

            // อยู่ในกลุ่มเดียวกันอยู่แล้ว
            if (rx == ry) {
                ans.push_back(true);
                continue;
            }

            // ตรวจ restrictions ว่า req ปัจจุบันจะทำพังหรือไม่
            bool allowed = true;
            for (const auto& res : restrictions) {
                int ru = dsu.find(res[0]);
                int rv = dsu.find(res[1]);
                // ถ้าสองกลุ่มจะถูกทำให้เชื่อมกัน
                if ((ru == rx && rv == ry) || (ru == ry && rv == rx)) {
                    allowed = false;
                    break;
                }
            }

            // รวมกลุ่มถ้า req ผ่าน
            if (allowed) {
                dsu.unite(rx, ry);
            }

            ans.push_back(allowed);
        }

        return ans;
    }
};