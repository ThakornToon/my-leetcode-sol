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
    void dfs(TreeNode* node, int cur_min, int cur_max, int& ans) {
        if (!node) return;
        
        // cur_min, cur_max คือค่าบรรพบุรุษที่น้อยสุดและมากสุด (a)
        int diff_min = abs(node->val - cur_min);
        int diff_max = abs(node->val - cur_max);
        ans = max({ans, diff_min, diff_max});

        int next_min = min(cur_min, node->val);
        int next_max = max(cur_max, node->val);

        dfs(node->left, next_min, next_max, ans);
        dfs(node->right, next_min, next_max, ans);
    }

public:
    int maxAncestorDiff(TreeNode* root) {
        if (!root) return 0;
        int ans = 0;
        dfs(root, root->val, root->val, ans);
        return ans;
    }
};