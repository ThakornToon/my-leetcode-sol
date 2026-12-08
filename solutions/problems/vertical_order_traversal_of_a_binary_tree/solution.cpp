/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    void dfs(TreeNode* node, int row, int col, vector<tuple<int, int, int>>& nodes) {
        if (!node) return;
        nodes.emplace_back(col, row, node->val);
        dfs(node->left, row + 1, col - 1, nodes);
        dfs(node->right, row + 1, col + 1, nodes);
    }

public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        // dfs เก็บค่าและตำแหน่ง (col, row, val)
        vector<tuple<int, int, int>> nodes;
        dfs(root, 0, 0, nodes);

        // เรียงน้อยไปมากตาม col->row->val
        sort(nodes.begin(), nodes.end());

        vector<vector<int>> ans;  // เก็บ val ทั้งหมดของแต่ละ col
        for (size_t i = 0; i < nodes.size(); ) {
            int cur_col = get<0>(nodes[i]);
            vector<int> column_vals;

            while (i < nodes.size() && get<0>(nodes[i]) == cur_col) {
                column_vals.push_back(get<2>(nodes[i]));
                ++i;
            }
            ans.push_back(std::move(column_vals));
        }

        return ans;
    }
};