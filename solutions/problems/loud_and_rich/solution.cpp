class Solution {
private:
    int dfs(int u, const vector<vector<int>>& adj, const vector<int>& quiet, vector<int>& ans) {
        if (ans[u] != -1) {
            return ans[u];
        }
        
        int best = u;

        // หา richer
        for (int v : adj[u]) {
            int cand = dfs(v, adj, quiet, ans);  // best candidate 
            if (quiet[cand] < quiet[best]) {
                best = cand;
            }
        }
        ans[u] = best;
        return best;
    }

public:
    vector<int> loudAndRich(vector<vector<int>>& richer, vector<int>& quiet) {
        int n = quiet.size();
        vector<vector<int>> adj(n);  
        
        // สร้างกราฟ Less Rich -> Richer
        for (const auto& r : richer) {
            adj[r[1]].push_back(r[0]);
        }

        // หา lowest quiet richer ของแต่ละโหนด
        vector<int> ans(n, -1);
        for (int i = 0; i < n; ++i) {
            dfs(i, adj, quiet, ans);
        }
        return ans;
    }
};