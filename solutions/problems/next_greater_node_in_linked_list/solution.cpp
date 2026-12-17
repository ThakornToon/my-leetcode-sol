/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    vector<int> nextLargerNodes(ListNode* head) {
        vector<int> vals;
        for (ListNode* cur = head; cur != nullptr; cur = cur->next) {
            vals.push_back(cur->val);
        }

        int n = vals.size();
        vector<int> ans(n, 0);
        stack<int> st; // เก็บ index ที่มีค่าลดลงเท่านั้น

        // ถ้าค่าลดลงเอาเก็บ st ถ้าเจอค่ามากกว่าดึงค่าก่อนหน้าออกมาจาก st
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && vals[st.top()] < vals[i]) {
                ans[st.top()] = vals[i];
                st.pop();
            }
            st.push(i);
        }

        return ans;
    }
};