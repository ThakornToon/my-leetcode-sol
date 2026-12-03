class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;

        // Bellman-Ford Algorithm 
        // คิดการเดินทีละ step จนครบ k จาก src -> dst
        for (int i = 0; i <= k; ++i) {
            vector<int> temp = dist;
            for (const auto& f : flights) {
                int u = f[0];  // from
                int v = f[1];  // to
                int w = f[2];  // weight
                if (dist[u] != INT_MAX && dist[u] + w < temp[v]) {
                    temp[v] = dist[u] + w;  // จาก src -> .. -> u -> v
                }
            }
            dist = std::move(temp);
        }

        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};