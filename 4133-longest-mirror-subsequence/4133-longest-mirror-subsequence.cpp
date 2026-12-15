#define N 2015
#define OFFSET 1005
#define ll long long
class Solution {
public:
    vector<vector<ll>> solve(vector<int>& nums) {
        int n = nums.size();
        vector<vector<ll>> dp(n + 1, vector<ll>(N));
        dp[0][0 + OFFSET] = (1 << 0);
        for (int i = 0; i < n; ++i)
            for (int j = N - 1; j >= 0; --j) if (dp[i][j]) {
                dp[i + 1][j] |= dp[i][j];
                if (j + nums[i] < N) dp[i + 1][j + nums[i]] |= (dp[i][j] << 1);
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
            for (int j = 0; j < N; ++j) if (dpu[nu][j] & dpv[nv][j])
                ans = max(ans, 2 * (64 - __builtin_clzll(dpu[nu][j] & dpv[nv][j]) - 1) + 1);
        }
        for (int i = 0; i < n - 1; ++i) {
            int nu = i + 1, nv = n - nu;
            for (int j = 0; j < N; ++j) if (dpu[nu][j] & dpv[nv][j])
                ans = max(ans, 2 * (64 - __builtin_clzll(dpu[nu][j] & dpv[nv][j]) - 1));
        }
        return ans;
    }
};