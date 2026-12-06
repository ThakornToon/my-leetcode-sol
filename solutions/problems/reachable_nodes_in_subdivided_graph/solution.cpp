class Solution {
public:
    int reachableNodes(vector<vector<int>>& edges, int maxMoves, int n) {
        using P = pair<int, int>; // (dist, node)
        vector<vector<P>> adj(n);  // เก็บเพื่อนที่เดินออกไปหาได้
        for (const auto& e : edges) {
            int u = e[0], v = e[1], cnt = e[2];
            int w = cnt + 1;  // จำนวนโหนดย่อยระหว่างเส้นเชื่อม
            // Two Direction
            adj[u].push_back({w, v});
            adj[v].push_back({w, u});
        }

        // dist[i] = ระยะที่สั้นสุดจาก 0 ไปที่ i
        vector<int> dist(n, INT_MAX);
        dist[0] = 0;

        // เรียงน้อยไปมาก
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({0, 0});

        // Dijkstra's หาเส้นทางสั้นสุดก่อน
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;

            // ไปที่ v 
            for (const auto& [w, v] : adj[u]) {
                // ตรวจว่าทำได้ดีขึ้นไหม
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        int ans = 0;

        // นับว่าเราสามารถเดินจาก 0 ไป i ได้กี่โหนด(โหนดแท้)
        for (int i = 0; i < n; ++i) {
            if (dist[i] <= maxMoves) {
                ans++;
            }
        }

        // นับโหนดย่อยระหว่างทางบนเส้นเชื่อมที่ไปถึงได้
        for (const auto& e : edges) {
            // เราสามารถเดินเข้าไปเก็บโหนดย่อยบนเส้นเชื่อมนี้ได้จาก 2 ทาง คือเดินออกจาก u และเดินออกจาก v
            int u = e[0], v = e[1], cnt = e[2];  
            int from_u = (dist[u] <= maxMoves) ? (maxMoves - dist[u]) : 0;  // จำนวนโหนดย่อยจาก 0 -> .. -> u -> ยังไปได้อีก from_u
            int from_v = (dist[v] <= maxMoves) ? (maxMoves - dist[v]) : 0;  // จำนวนโหนดย่อยจาก 0 -> .. -> v -> ยังไปได้อีก from_v
            ans += std::min(cnt, from_u + from_v);  // กินจากทางซ้ายและทางขวาของเส้นเชื่อม (u, v)
        }

        return ans;
    }
};