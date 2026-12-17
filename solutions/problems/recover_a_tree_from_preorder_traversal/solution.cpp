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
    // Root->Left->Right
    TreeNode* recoverFromPreorder(string traversal) {
        vector<TreeNode*> st;  // เก็บเส้นทางปัจจุบันไว้
        int n = traversal.size();
        int i = 0;

        while (i < n) {
            // นับความลึกของโหนด
            int depth = 0;
            while (i < n && traversal[i] == '-') {
                ++depth;
                ++i;
            }

            // อ่าน val
            int val = 0;
            while (i < n && traversal[i] >= '0' && traversal[i] <= '9') {
                val = val * 10 + (traversal[i] - '0');
                ++i;
            }

            // ถ้าเส้นทางปัจจุบันลึกเกินไปให้ถอยเพื่อเดินไปโหนดใหม่
            while (st.size() > depth) {
                st.pop_back();
            }

            // ต่อกิ่งแล้วเดินต่อ
            TreeNode* node = new TreeNode(val);
            if (!st.empty()) {
                TreeNode* parent = st.back();
                if (parent->left == nullptr) {
                    parent->left = node;
                } else {
                    parent->right = node;
                }
            }

            st.push_back(node);
        }

        return st.empty() ? nullptr : st.front();
    }
};