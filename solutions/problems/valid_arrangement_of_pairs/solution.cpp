class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        // หากกราฟมี Eulerian Path (ที่ไม่ใช่วงจรปิด) จะมีโหนดเริ่มต้นเพียงโหนดเดียวที่มี out_degree[u] - in_degree[u] == 1
        // หากทุกโหนดมี out_degree == in_degree (เป็น Eulerian Circuit) ให้เลือกโหนดใดก็ได้ที่มี out_degree > 0

        unordered_map<int, vector<int>> adj;  // adj list from -> to 
        unordered_map<int, int> out_deg;  // node -> out deg
        unordered_map<int, int> in_deg;  // node -> in deg

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            out_deg[u]++;
            in_deg[v]++;
        }

        // คำนวณผลต่าง out deg - in deg หาจุดเริ่มต้น
        int start = pairs[0][0];
        for (const auto& [u, deg] : out_deg) {
            if (deg - in_deg[u] == 1) {
                start = u;
                break;
            }
        }

        // dfs หา Euler Path, Eule Curcuit
        vector<vector<int>> ans;
        ans.reserve(pairs.size());

        // dfs จะหยุดถ้าใช้เส้น out deg หมดแล้ว
        auto dfs = [&](auto& self, int u) -> void {
            auto& neighbors = adj[u];  
            
            // เดินจาก u ไปโหนดอื่นๆ
            while (!neighbors.empty()) {
                int v = neighbors.back();
                neighbors.pop_back();
                self(self, v);
                // ตัวที่ถูก push ก่อนจะเป็นทางตัน(ต้องเดินมาทีหลังสุด) แล้วย้อนขึ้นมาที่โหนด u เพื่อลองเดินไปทางอื่นก่อน
                ans.push_back({u, v});
            }
        };

        dfs(dfs, start);
        std::reverse(ans.begin(), ans.end());
        return ans;
    }
};