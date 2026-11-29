class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n), rank(n, 0);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        auto find = [&](auto& self, int x) -> int {
            if (parent[x] != x) {
                parent[x] = self(self, parent[x]);
            }
            return parent[x];
        };

        auto unite = [&](int a, int b) -> void {
            if (rank[a] < rank[b]) {
                parent[a] = b;
            } else if (rank[a] > rank[b]) {
                parent[b] = a;
            } else {
                parent[b] = a;
                ++rank[a];
            }
        };

        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int ru = find(find, req[0]);
            int rv = find(find, req[1]);

            if (ru == rv) {
                ans.push_back(true);
                continue;
            }

            bool allowed = true;
            for (const auto& res : restrictions) {
                int rx = find(find, res[0]);
                int ry = find(find, res[1]);

                if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                unite(ru, rv);
            }
            ans.push_back(allowed);
        }
        return ans;
    }
};