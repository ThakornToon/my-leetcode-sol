class Solution {
private:
    // DSU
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
        if (ra == rb) return;

        if (ra < rb) {
            parent[rb] = ra;
        } else {
            parent[ra] = rb;
        }
    }

public:
    string smallestEquivalentString(string s1, string s2, string baseStr) {
        for (int i = 0; i < 26; ++i) {
            parent[i] = i;
        }

        for (size_t i = 0; i < s1.size(); ++i) {
            unite(s1[i] - 'a', s2[i] - 'a');
        }

        for (char& ch : baseStr) {
            // root parent จะเป็นค่าน้อยสุดในกลุ่มเสมอ
            ch = 'a' + find(ch - 'a');
        }

        return baseStr;
    }
};