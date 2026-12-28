class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                diff[l] += 1;
                diff[r + 1] -= 1;
            }
        }
        vector<int> cov(n, 0);
        int running = 0;
        for (int i = 0; i < n; ++i) {
            running += diff[i];
            cov[i] = running;
        }

        int ans = 0;
        int i = 0;
        while (i < n) {
            if (cov[i] > 0) {
                ++i;
                continue;
            }
            ++ans;
            i += 3;
        }

        return ans;
    }
};