class Solution {
public:
    int solve(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        vector<int> dp(m);
        for (int j = 0; j < m; ++j) dp[j] = grid[n - 1][j];
        int ans = 0;
        for (int i = n - 2; i >= 0; --i) {
            vector<int> ndp(m);
            for (int j = 0; j < m; ++j) {
                if (grid[i][j] != 0) {
                    ndp[j] = 1;
                    if (j > 0 && j < m - 1 && grid[i + 1][j] == 1) {
                        ndp[j] += min(dp[j - 1], dp[j + 1]);
                    }
                }
                if (ndp[j] >= 2) ans += ndp[j] - 1;
            }
            swap(dp, ndp);
        }
        return ans;
    }
    int countPyramids(vector<vector<int>>& grid) {
        int ans = solve(grid);
        int n = grid.size(), m = grid[0].size();
        for (int i = 0, k = n - 1; i < k; i++, k--) 
            for (int j = 0; j < m; j++) swap(grid[i][j], grid[k][j]);
        ans += solve(grid);
        return ans;
    }
};