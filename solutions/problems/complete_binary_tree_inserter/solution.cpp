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
class CBTInserter {
private:
    TreeNode* root;
    vector<TreeNode*> nodes;  // ไล่เติมเต็มทีละ node ตามความสำคัญ
    size_t parent_idx = 0;

    void next_to_fill() {
        while (parent_idx < nodes.size() &&
               nodes[parent_idx]->left != nullptr &&
               nodes[parent_idx]->right != nullptr) {
            ++parent_idx;
        }
    }

public:
    CBTInserter(TreeNode* root) {
        if (!root) return;
        nodes.push_back(root);
        this->root = root;

        // BFS
        for (size_t i = 0; i < nodes.size(); ++i) {
            if (nodes[i]->left) nodes.push_back(nodes[i]->left);
            if (nodes[i]->right) nodes.push_back(nodes[i]->right);
        }

        // หาโหนดที่ต้องใส่ตาม level
        next_to_fill();
    }
    
    int insert(int val) {
        TreeNode* parent = nodes[parent_idx];  // node ที่จะเติม
        TreeNode* child = new TreeNode(val);
        nodes.push_back(child);

        if (!parent->left) {
            parent->left = child;
        } else {
            parent->right = child;
            next_to_fill();
        }

        return parent->val;
    }
    
    TreeNode* get_root() {
        return root;
    }
};

/**
 * Your CBTInserter object will be instantiated and called as such:
 * CBTInserter* obj = new CBTInserter(root);
 * int param_1 = obj->insert(val);
 * TreeNode* param_2 = obj->get_root();
 */