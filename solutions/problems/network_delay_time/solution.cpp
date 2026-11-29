class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        using P = pair<int, int>;  // (dist, node)
        vector<vector<P>> adj(n + 1);  // เก็บ adj node ว่า weight เท่าไร
        for (const auto& t : times) {
            adj[t[0]].push_back({t[2], t[1]});
        }

        vector<int> dist(n + 1, INT_MAX);  // ระยะทางที่สั้นที่สุดในการเริ่มจาก k ไปยังโหนดอื่นๆ
        dist[k] = 0;

        // Dijkstra's Algorithm (Shortest Path from Source k)
        priority_queue<P, vector<P>, greater<P>> pq;  
        pq.push({0, k});

        while (!pq.empty()) {
            auto [d, u] = pq.top();  // พิจารณาเส้นทางที่สั้นสุดในการเดินต่อ
            pq.pop();

            // แย่กว่าที่เคยคิดมาก่อน
            if (d > dist[u]) continue;

            // เดินต่อไปในทุกเส้นทางออกจากโหนด u
            for (const auto& [w, v] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        // หา max ของ min
        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (dist[i] == INT_MAX) return -1;
            ans = max(ans, dist[i]);
        }
        return ans;
    }
};