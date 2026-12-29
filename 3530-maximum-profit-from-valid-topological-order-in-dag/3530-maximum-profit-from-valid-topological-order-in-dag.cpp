class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            prereq[e[1]] |= (1 << e[0]);
        }

        int fullMask = (1 << n) - 1;
        vector<long long> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask < fullMask; ++mask) {
            if (dp[mask] < 0) continue;
            int pos = __builtin_popcount(static_cast<unsigned int>(mask)) + 1;

            for (int v = 0; v < n; ++v) {
                if ((mask & (1 << v)) == 0 && (mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | (1 << v);
                    long long cand = dp[mask] + 1LL * score[v] * pos;
                    if (cand > dp[nextMask]) {
                        dp[nextMask] = cand;
                    }
                }
            }
        }
        return static_cast<int>(dp[fullMask]);
    }
};