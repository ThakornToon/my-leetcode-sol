class Solution {
private:
    // 0 = unvisited, 1 = visited, 2 = safe node
    bool isSafe(int u, vector<vector<int>>& graph, vector<int>& state) {
        if (state[u] != 0) {
            return state[u] == 2;
        }

        state[u] = 1;  // visited or not safe

        // เดินออกไปทุกทาง
        for (int v : graph[u]) {
            if (state[v] == 1 || !isSafe(v, graph, state)) {
                return false;
            }
        }

        state[u] = 2;  // safe node
        return true;
    }
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> state(n, 0);  // mark node ระหว่าง dfs
        vector<int> safe_nodes;  // เก็บ safe node ที่พบระหว่าง dfs

        for (int i = 0; i < n; ++i) {
            if (isSafe(i, graph, state)) {
                safe_nodes.push_back(i);
            }
        }

        return safe_nodes;
    }
};