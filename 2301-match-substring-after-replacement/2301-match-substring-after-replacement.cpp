class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());
        if (m > n) {
            return false;
        }

        bool canMap[128][128] = {false};
        for (int c = 0; c < 128; ++c) {
            canMap[c][c] = true;
        }
        for (const auto& rule : mappings) {
            unsigned char oldChar = static_cast<unsigned char>(rule[0]);
            unsigned char newChar = static_cast<unsigned char>(rule[1]);
            canMap[oldChar][newChar] = true;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char subChar = static_cast<unsigned char>(sub[j]);
                unsigned char sChar = static_cast<unsigned char>(s[i + j]);
                if (!canMap[subChar][sChar]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }

        return false;
    }
};