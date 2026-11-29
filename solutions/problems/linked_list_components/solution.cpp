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
    int numComponents(ListNode* head, vector<int>& nums) {
        unordered_set<int> num_set(nums.begin(), nums.end());
        int count = 0;
        bool in_component = false;

        ListNode* curr = head;
        while (curr != nullptr) {
            if (num_set.find(curr->val) != num_set.end()) {
                if (!in_component) {
                    count++;
                    in_component = true;
                }
            } else {
                in_component = false;
            }
            curr = curr->next;
        }

        return count;
    }
};