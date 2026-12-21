class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n1 = s1.size(), n2 = s2.size();
        unordered_set<long long> visited;

        auto getLengths = [](const string& s, int start) {
            vector<pair<int, int>> res; 
            int val = 0;
            for (int k = start; k < (int)s.size() && isdigit(s[k]); ++k) {
                val = val * 10 + (s[k] - '0');
                res.push_back({val, k + 1});
            }
            return res;
        };

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n1 && j == n2) return diff == 0;

            long long state = ((long long)i * (n2 + 1) + j) * 2005LL + (diff + 1002);
            if (visited.count(state)) return false;
            visited.insert(state);

            if (diff > 0) {
                if (j < n2 && !isdigit(s2[j])) {
                    if (self(self, i, j + 1, diff - 1)) return true;
                }
                if (j < n2 && isdigit(s2[j])) {
                    for (auto [val, nj] : getLengths(s2, j)) {
                        if (self(self, i, nj, diff - val)) return true;
                    }
                }
                return false;
            }

            if (diff < 0) {
                if (i < n1 && !isdigit(s1[i])) {
                    if (self(self, i + 1, j, diff + 1)) return true;
                }
                if (i < n1 && isdigit(s1[i])) {
                    for (auto [val, ni] : getLengths(s1, i)) {
                        if (self(self, ni, j, diff + val)) return true;
                    }
                }
                return false;
            }

            if (i < n1 && j < n2 && !isdigit(s1[i]) && !isdigit(s2[j])) {
                return s1[i] == s2[j] && self(self, i + 1, j + 1, 0);
            }
            if (i < n1 && isdigit(s1[i])) {
                for (auto [val, ni] : getLengths(s1, i)) {
                    if (self(self, ni, j, val)) return true;
                }
            }
            if (j < n2 && isdigit(s2[j])) {
                for (auto [val, nj] : getLengths(s2, j)) {
                    if (self(self, i, nj, -val)) return true;
                }
            }
            return false;
        };
        return dfs(dfs, 0, 0, 0);
    }
};