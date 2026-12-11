class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        vector<int> leftMatch(n, m);
        int p = 0;
        for (int i = 0; i < n; ++i) {
            if (p >= m) {
                leftMatch[i] = m;
                continue;
            }
            leftMatch[i] = p;
            while (p < m && t[p] != s[i]) {
                ++p;
            }
            if (p < m) {
                ++p;
            } else {
                p = m;
            }
        }

        if (p <= m && leftMatch[n - 1] < m) {
            int check = 0;
            for (char c : t) {
                if (check < n && c == s[check]) ++check;
            }
            if (check == n) return true;
        }

        vector<int> rightMatch(n, -1);
        int q = m - 1;
        rightMatch[n - 1] = m - 1;
        for (int i = n - 2; i >= 0; --i) {
            while (q >= 0 && t[q] != s[i + 1]) {
                --q;
            }
            if (q >= 0) {
                rightMatch[i] = q - 1;
                --q;
            } else {
                rightMatch[i] = -1;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (leftMatch[i] <= rightMatch[i]) {
                return true;
            }
        }

        return false;
    }
};