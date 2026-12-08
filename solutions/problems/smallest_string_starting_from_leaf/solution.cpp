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
    void dfs(TreeNode* node, string& path, string& best) {
        if (!node) return;

        path.push_back('a' + node->val);

        if (!node->left && !node->right) {
            string candidate = path;
            reverse(candidate.begin(), candidate.end());
            if (best.empty() || candidate < best) {
                best = std::move(candidate);
            }
        } else {
            dfs(node->left, path, best);
            dfs(node->right, path, best);
        }

        // backtrack
        path.pop_back();
    }

public:
    string smallestFromLeaf(TreeNode* root) {
        string path;
        string best;
        dfs(root, path, best);
        return best;
    }
};