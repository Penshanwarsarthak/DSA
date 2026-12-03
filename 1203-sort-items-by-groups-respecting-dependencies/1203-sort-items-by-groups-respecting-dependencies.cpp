class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGrp = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) group[i] = nextGrp++;
        }

        vector<vector<int>> itemAdj(n), grpAdj(nextGrp);
        vector<int> itemDeg(n, 0), grpDeg(nextGrp, 0);

        for (int i = 0; i < n; ++i) {
            for (int pre : beforeItems[i]) {
                itemAdj[pre].push_back(i);
                ++itemDeg[i];

                int gPre = group[pre], gCur = group[i];
                if (gPre != gCur) {
                    grpAdj[gPre].push_back(gCur);
                    ++grpDeg[gCur];
                }
            }
        }

        auto topoSort = [](int sz, vector<vector<int>>& adj, vector<int>& deg) {
            queue<int> q;
            for (int i = 0; i < sz; ++i) {
                if (deg[i] == 0) q.push(i);
            }
            vector<int> order;
            order.reserve(sz);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);
                for (int v : adj[u]) {
                    if (--deg[v] == 0) q.push(v);
                }
            }
            return (int)order.size() == sz ? order : vector<int>{};
        };

        vector<int> itemOrder = topoSort(n, itemAdj, itemDeg);
        if (itemOrder.empty()) return {};

        vector<int> grpOrder = topoSort(nextGrp, grpAdj, grpDeg);
        if (grpOrder.empty()) return {};

        vector<vector<int>> grpItems(nextGrp);
        for (int it : itemOrder) {
            grpItems[group[it]].push_back(it);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : grpOrder) {
            for (int it : grpItems[g]) {
                ans.push_back(it);
            }
        }
        return ans;
    }
};