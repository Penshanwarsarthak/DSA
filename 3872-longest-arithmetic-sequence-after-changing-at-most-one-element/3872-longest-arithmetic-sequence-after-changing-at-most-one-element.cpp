class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<long long> d(n, 0);
        for (int i = 1; i < n; ++i) {
            d[i] = 1LL * nums[i] - nums[i - 1];
        }

        vector<int> f(n, 2), g(n, 2);
        f[0] = 1;
        g[n - 1] = 1;

        int ans = 2;
        for (int i = 2; i < n; ++i) {
            if (d[i] == d[i - 1]) {
                f[i] = f[i - 1] + 1;
            }
            ans = max(ans, f[i]);
        }

        for (int i = n - 3; i >= 0; --i) {
            if (d[i + 1] == d[i + 2]) {
                g[i] = g[i + 1] + 1;
            }
            ans = max(ans, g[i]);
        }

        for (int i = 0; i < n; ++i) {
            if (i > 0) {
                ans = max(ans, min(n, f[i - 1] + 1));
            }
            if (i + 1 < n) {
                ans = max(ans, min(n, g[i + 1] + 1));
            }
            if (i > 0 && i + 1 < n) {
                long long span = 1LL * nums[i + 1] - nums[i - 1];
                if (span % 2 == 0) {
                    long long diff = span / 2;
                    int k = 3;
                    if (i > 1 && d[i - 1] == diff) {
                        k += f[i - 1] - 1;
                    }
                    if (i + 2 < n && d[i + 2] == diff) {
                        k += g[i + 1] - 1;
                    }
                    ans = max(ans, min(n, k));
                }
            }
        }
        return ans;
    }
};