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
    TreeNode* build(const vector<int>& preorder, int& idx, int bound) {
        // idx คือ root ปัจจุบัน
        if (idx == preorder.size() || preorder[idx] > bound) {
            return nullptr;
        }

        int val = preorder[idx++];
        TreeNode* root = new TreeNode(val);
        root->left = build(preorder, idx, val);  // ไล่ทางซ้าย(<=val)
        root->right = build(preorder, idx, bound);  // ส่วนที่เหลือคือทางขวา
        return root;
    }

public:
    // Root->Left->Right
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        int idx = 0;
        return build(preorder, idx, INT_MAX);
    }
};