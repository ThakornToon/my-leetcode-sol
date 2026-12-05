class Solution {
private:
    // dfs backtrack
    void dfs(int u, int target, const vector<vector<int>>& graph,
             vector<int>& path, vector<vector<int>>& ans) {
        if (u == target) {
            ans.push_back(path);
            return;
        }

        // ลองไปทุกเส้นทาง
        for (int v : graph[u]) {
            path.push_back(v);
            dfs(v, target, graph, path, ans);
            path.pop_back();
        }
    }
public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<vector<int>> ans;
        if (n == 0) return ans;

        vector<int> path = {0};
        dfs(0, n - 1, graph, path, ans);
        return ans;
    }
};