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
    unordered_map<int, int> post_idx;

    /* 
        ใน preorder[pre_start] จะเป็น Root ของ Subtree ปัจจุบันเสมอ (และต้องตรงกับ postorder[post_end])

        โหนดถัดไปใน preorder คือ preorder[pre_start + 1] จะเป็น รากของ Left Subtree (หากยังมีโหนดลูกเหลืออยู่)

        ค้นหาตำแหน่งของ preorder[pre_start + 1] ในอาเรย์ postorder สมมติอยู่ที่ดัชนี idx (ในช่วง post_start..=post_end-1)

        จำนวนโหนดทั้งหมดใน Left Subtree คือ left_size = idx - post_start + 1
    */
    TreeNode* build(vector<int>& pre, int pre_l, int pre_r, 
                    vector<int>& post, int post_l, int post_r) {
        if (pre_l > pre_r) {
            return nullptr;
        }

        TreeNode* root = new TreeNode(pre[pre_l]);  // รากของ subtree
        if (pre_l == pre_r) {
            return root;
        }

        int left_root_val = pre[pre_l + 1];
        int idx = post_idx[left_root_val];  // ตำแหน่ง left_root_val ใน post order
        int left_size = idx - post_l + 1;  // ขนาด subtree ทางซ้าย(จุดแบ่งใน post order)

        // สร้าง subtree ซ้าย-ขวา ของ root
        root->left = build(pre, pre_l + 1, pre_l + left_size, post, post_l, idx);
        root->right = build(pre, pre_l + left_size + 1, pre_r, post, idx + 1, post_r - 1);
        return root;
    }
public:
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        int n = postorder.size();
        for (int i = 0; i < n; ++i) {
            post_idx[postorder[i]] = i;
        }

        return build(preorder, 0, n - 1, postorder, 0, n - 1);
    }
};