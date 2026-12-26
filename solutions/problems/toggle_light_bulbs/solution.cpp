class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<bool> is_on(101, false);
        for (int b : bulbs) {
            is_on[b] = !is_on[b];
        }

        vector<int> ans;
        for (int i = 1; i <= 100; i++) {
            if (is_on[i]) {
                ans.push_back(i);
            }
        }
        return ans;
    }
};