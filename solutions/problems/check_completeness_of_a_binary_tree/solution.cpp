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
public:
    bool isCompleteTree(TreeNode* root) {
        if (!root) return true;

        queue<TreeNode*> q;
        q.push(root);
        bool seen_null = false;

        // BFS
        while (!q.empty()) {
            TreeNode* cur = q.front();
            q.pop();

            if (!cur) {
                seen_null = true;
            } else {
                if (seen_null) {
                    return false;
                }
                q.push(cur->left);
                q.push(cur->right);
            }
        }

        return true;
    }
};