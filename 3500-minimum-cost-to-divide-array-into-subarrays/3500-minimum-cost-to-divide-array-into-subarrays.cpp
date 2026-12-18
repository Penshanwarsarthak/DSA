class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        long long totalCost = prefCost[n];
        const long long INF = (1LL << 62);
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;

        for (int i = 1; i <= n; ++i) {
            long long best = INF;
            for (int p = 0; p < i; ++p) {
                long long segCost = prefNums[i] * (prefCost[i] - prefCost[p])
                                  + 1LL * k * (totalCost - prefCost[p]);
                best = min(best, dp[p] + segCost);
            }
            dp[i] = best;
        }

        return dp[n];
    }
};