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
    bool isCousins(TreeNode* root, int x, int y) {
        if (!root) return false;

        queue<pair<TreeNode*, TreeNode*>> q;  // เก็บ (curr, parent)
        q.push({root, nullptr});
        
        // BFS ทีละ level
        while (!q.empty()) {
            int sz = q.size();
            TreeNode* parent_x = nullptr;
            TreeNode* parent_y = nullptr;
            bool found_x = false;
            bool found_y = false;

            for (int i = 0; i < sz; ++i) {
                auto [node, parent] = q.front();
                q.pop();

                if (node->val == x) {
                    found_x = true;
                    parent_x = parent;
                } else if (node->val == y) {
                    found_y = true;
                    parent_y = parent;
                }

                if (node->left) q.push({node->left, node});
                if (node->right) q.push({node->right, node});
            }

            // check ใน level เดียวกัน
            if (found_x && found_y) {
                return parent_x != parent_y;
            }
            if (found_x || found_y) {
                return false;
            }
        }

        return false;
    }
};