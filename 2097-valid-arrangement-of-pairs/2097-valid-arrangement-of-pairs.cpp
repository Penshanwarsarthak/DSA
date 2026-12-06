#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDeg, inDeg;

        adj.reserve(pairs.size() * 2);
        outDeg.reserve(pairs.size() * 2);
        inDeg.reserve(pairs.size() * 2);

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int start = pairs[0][0];
        for (const auto& [node, deg] : outDeg) {
            if (deg - inDeg[node] == 1) {
                start = node;
                break;
            }
        }

        vector<pair<int, int>> edges;
        edges.reserve(pairs.size());

        vector<pair<int, int>> stk; 
        stk.push_back({start, -1});

        while (!stk.empty()) {
            int u = stk.back().first;
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                stk.push_back({v, u});
            } else {
                int prev = stk.back().second;
                stk.pop_back();
                if (prev != -1) {
                    edges.push_back({prev, u});
                }
            }
        }

        reverse(edges.begin(), edges.end());

        vector<vector<int>> ans;
        ans.reserve(edges.size());
        for (const auto& [u, v] : edges) {
            ans.push_back({u, v});
        }
        return ans;
    }
};