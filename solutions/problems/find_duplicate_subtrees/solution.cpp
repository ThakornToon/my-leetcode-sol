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
    unordered_map<string, int> freq;
    vector<TreeNode*> res;

    // Post Order (Root->L->R)
    string serialize(TreeNode* node) {
        if (node == nullptr) {
            return "#";
        }
        string left = serialize(node->left);
        string right = serialize(node->right);
        string serial = to_string(node->val) + "," + left + "," + right;

        // บันทึก subtree ปัจจุบัน 
        freq[serial]++;

        // เจอซ้ำ
        if (freq[serial] == 2) {
            res.push_back(node);
        }
        return serial;
    }

public:
    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        serialize(root);
        return res;
    }
};