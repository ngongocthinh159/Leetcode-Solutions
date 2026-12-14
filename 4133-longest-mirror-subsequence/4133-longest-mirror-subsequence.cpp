#define N 2015
#define OFFSET 1005
class Solution {
public:
    vector<vector<vector<bool>>> solve(vector<int>& nums) {
        int n = nums.size();
        vector<vector<vector<bool>>> dp(n + 1,
            vector<vector<bool>>(n + 1,
                vector<bool>(N)));
        dp[0][0][0 + OFFSET] = 1;
        for (int i = 0; i < n; ++i) {
            for (int sz = 0; sz <= n; sz++)
                for (int j = N - 1; j >= 0; --j) {
                    if (dp[i][sz][j]) {
                        dp[i + 1][sz][j] = 1;
                        if (j + nums[i] < N)
                            dp[i + 1][sz + 1][j + nums[i]] = 1;
                    }
                }
        }
            
        return dp;
    }
    int longestMirrorSubsequence(vector<int>& nums) {
        int ans = 1;
        int n = nums.size();
        auto dpu = solve(nums);
        reverse(nums.begin(), nums.end());
        auto dpv = solve(nums);
        for (int i = 1; i < n - 1; ++i) {
            int nu = i, nv = n - nu - 1;
            for (int sz = 1; sz <= min(nu, nv); ++sz)
                for (int j = 0; j < N; ++j) if (dpu[nu][sz][j] && dpv[nv][sz][j]) 
                    ans = max(ans, 2 * sz + 1);
        }
        for (int i = 0; i < n - 1; ++i) {
            int nu = i + 1, nv = n - nu;
            for (int sz = 1; sz <= min(nu, nv); ++sz)
                for (int j = 0; j < N; ++j) if (dpu[nu][sz][j] && dpv[nv][sz][j]) 
                    ans = max(ans, 2 * sz);
        }
        return ans;
    }
};