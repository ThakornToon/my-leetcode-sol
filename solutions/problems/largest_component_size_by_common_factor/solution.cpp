class DSU {
public:
    vector<int> parent;
    DSU(int n) : parent(n) {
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
            parent[ra] = rb;
        }
    }
};

class Solution {
public:
    int largestComponentSize(vector<int>& nums) {
        int max_val = *std::max_element(nums.begin(), nums.end());

        // spf[i] = smallest prime factor of i
        vector<int> spf(max_val + 1);  
        for (int i = 0; i <= max_val; ++i) spf[i] = i;
        for (int i = 2; i * i <= max_val; ++i) {
            // หาก i เป็น prime
            if (spf[i] == i) {
                // i * x = j เราจะรู้ว่า x >= i ดังนั้น j >= i**2 แล้วคำนวณพหุคูณไปเรื่อยๆ
                for (int j = i * i; j <= max_val; j += i) {
                    if (spf[j] == j) {
                        spf[j] = i;
                    }
                }
            }
        }

        DSU dsu(max_val + 1);

        // ตรวจตัวเลขหา prime factor แยกตัวประกอบทั้งหมด
        for (int x : nums) {
            int cur = x;
            // เอาตัวเลข x นั้นไปใส่ในกลุ่มทุกกลุ่ม prime ที่หาร x ลงตัว
            while (cur > 1) {
                int p = spf[cur];
                dsu.unite(x, p);
                while (cur % p == 0) {
                    cur /= p;
                }
            }
        }

        // นับว่าตัว num แต่ละตัวอยู่ในกลุ่มไหนบ้าง(root parent) แล้วหากลุ่มที่ใหญ่สุด
        unordered_map<int, int> comp_size;
        int ans = 0;
        for (int x : nums) {
            int root = dsu.find(x);
            ans = max(ans, ++comp_size[root]);
        }

        return ans;
    }
};