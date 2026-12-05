class DSU {
private:
    vector<int> parent;
    int group;

public:
    DSU(int n) : parent(n), group(n) {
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
        if (ra != rb) {
            parent[rb] = ra;
            group--;
        }
    }

    int count() {
        return group;
    }
};

class Solution {
private:
    bool areSimilar(string& a, string& b) {
        int diff = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            if (a[i] != b[i]) {
                diff++;
                if (diff > 2) return false;
            }
        }
        return diff == 0 || diff == 2;
    }
public:
    int numSimilarGroups(vector<string>& strs) {
        int n = strs.size();
        DSU dsu(n);

        // ตรวจทุกคู่ว่าตัวไหนรวมกลุ่มกันได้บ้าง
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (areSimilar(strs[i], strs[j])) {
                    dsu.unite(i, j);
                }
            }
        }

        return dsu.count();
    }
};