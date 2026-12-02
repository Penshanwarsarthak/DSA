#include <bits/stdc++.h>
using namespace std;

class Solution {
    struct DSU {
        vector<int> p, sz;
        DSU(int n) : p(n), sz(n, 1) {
            iota(p.begin(), p.end(), 0);
        }
        int find(int x) {
            return p[x] == x ? x : p[x] = find(p[x]);
        }
        void unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return;
            if (sz[a] < sz[b]) swap(a, b);
            p[b] = a;
            sz[a] += sz[b];
        }
    };

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = (int)s.size();
        DSU dsu(n);
        for (const auto& pr : pairs) {
            dsu.unite(pr[0], pr[1]);
        }

        unordered_map<int, vector<int>> comps;
        comps.reserve(n);
        for (int i = 0; i < n; ++i) {
            comps[dsu.find(i)].push_back(i);
        }

        string ans = s;
        for (auto& [root, idxs] : comps) {
            string chars;
            chars.reserve(idxs.size());
            for (int idx : idxs) chars.push_back(s[idx]);
            sort(chars.begin(), chars.end());
            for (size_t i = 0; i < idxs.size(); ++i) {
                ans[idxs[i]] = chars[i];
            }
        }
        return ans;
    }
};