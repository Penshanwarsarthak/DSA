class Solution {
public:
    long long appealSum(string s) {
        long long last[26];
        fill(begin(last), end(last), -1LL);
        long long cur = 0, ans = 0;
        for (long long i = 0; i < static_cast<long long>(s.size()); ++i) {
            int c = s[i] - 'a';
            cur += i - last[c];
            last[c] = i;
            ans += cur;
        }
        return ans;
    }
};