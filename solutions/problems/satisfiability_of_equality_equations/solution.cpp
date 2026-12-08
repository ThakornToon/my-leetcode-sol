class Solution {
// DSU
private:
    int parent[26];

    int find(int x) {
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
    bool equationsPossible(vector<string>& equations) {
        for (int i = 0; i < 26; ++i) {
            parent[i] = i;
        }

        // จัดกลุ่มตัวอักษรที่มีความสัมพันธ์ ==
        for (const auto& eq : equations) {
            if (eq[1] == '=') {
                unite(eq[0] - 'a', eq[3] - 'a');
            }
        }

        // ตรวจกลุ่มตัวอักษรจากความสัมพันธ์ !=
        for (const auto& eq : equations) {
            if (eq[1] == '!') {
                if (find(eq[0] - 'a') == find(eq[3] - 'a')) {
                    return false;
                }
            }
        }

        return true;
    }
};