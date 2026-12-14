class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int total = 0;

        vector<vector<int>> down(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    int left = (r + 1 < m && c - 1 >= 0) ? down[r + 1][c - 1] : 0;
                    int mid = (r + 1 < m) ? down[r + 1][c] : 0;
                    int right = (r + 1 < m && c + 1 < n) ? down[r + 1][c + 1] : 0;
                    down[r][c] = 1 + min({left, mid, right});
                    if (down[r][c] > 1) {
                        total += down[r][c] - 1;
                    }
                }
            }
        }

        vector<vector<int>> up(m, vector<int>(n, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    int left = (r - 1 >= 0 && c - 1 >= 0) ? up[r - 1][c - 1] : 0;
                    int mid = (r - 1 >= 0) ? up[r - 1][c] : 0;
                    int right = (r - 1 >= 0 && c + 1 < n) ? up[r - 1][c + 1] : 0;
                    up[r][c] = 1 + min({left, mid, right});
                    if (up[r][c] > 1) {
                        total += up[r][c] - 1;
                    }
                }
            }
        }
        return total;
    }
};