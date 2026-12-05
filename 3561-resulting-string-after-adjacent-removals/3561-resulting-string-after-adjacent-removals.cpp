class Solution {
public:
    string resultingString(string s) {
        string ans;
        for (char c : s) {
            if (!ans.empty()) {
                int d = abs(ans.back() - c);
                if (d == 1 || d == 25) {
                    ans.pop_back();
                    continue;
                }
            }
            ans.push_back(c);
        }
        return ans;
    }
};