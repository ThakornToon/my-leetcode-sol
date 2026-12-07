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
    unordered_map<int, vector<TreeNode*>> memo;
public:
    vector<TreeNode*> allPossibleFBT(int n) {
        // จำนวนโหนดจะเป็นเลขคี่เท่านั้น
        if (n % 2 == 0) {
            return {};
        }

        if (n == 1) {
            return {new TreeNode(0)};
        }

        auto it = memo.find(n);
        if (it != memo.end()) {
            return it->second;
        }

        // ลองแบ่งขนาด subtree ทางซ้ายและขวาต่างๆที่เป็นไปได้
        vector<TreeNode*> res;
        for (int left_cnt = 1; left_cnt <= n - 2; left_cnt += 2) {
            int right_cnt = n - 1 - left_cnt;
            const auto& left_trees = allPossibleFBT(left_cnt);
            const auto& right_trees = allPossibleFBT(right_cnt);

            // รวมทุกรูปแบบที่เป็นไปได้
            for (TreeNode* l : left_trees) {
                for (TreeNode* r : right_trees) {
                    TreeNode* root = new TreeNode(0);
                    root->left = l;
                    root->right = r;
                    res.push_back(root);
                }
            }
        }

        memo[n] = res;
        return res;
    }
};