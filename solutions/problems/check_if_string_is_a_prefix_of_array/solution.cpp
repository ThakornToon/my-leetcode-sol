class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int pos = 0;
        int n = s.size();

        for (const auto& w : words) {
            if (w.size() > n - pos) {
                return false;
            }
            for (int j = 0; j < w.size(); ++j) {
                if (s[pos + j] != w[j]) {
                    return false;
                }
            }
            pos += w.size();
            if (pos == n) {
                return true;
            }
        }

        return false;
    }
};