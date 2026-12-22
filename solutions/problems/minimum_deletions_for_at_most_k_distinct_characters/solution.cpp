class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {0};
        for (char ch : s) {
            ++freq[ch - 'a'];
        }

        vector<int> counts;
        for (int f : freq) {
            if (f > 0) {
                counts.push_back(f);
            }
        }

        int distinct = counts.size();
        if (distinct <= k) {
            return 0;
        }

        sort(counts.begin(), counts.end());  // น้อยไปมาก

        int deletions = 0;
        int to_remove = distinct - k;
        for (int i = 0; i < to_remove; ++i) {
            deletions += counts[i];
        }

        return deletions;
    }
};