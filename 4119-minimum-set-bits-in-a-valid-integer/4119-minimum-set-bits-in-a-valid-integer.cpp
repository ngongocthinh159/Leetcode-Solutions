class Solution {
public:
    int minSetBits(vector<int>& nums, int k) {
        int n = nums.size();
        int m = n - k + 1;
        int mx = *max_element(nums.begin(), nums.end());
        if (mx == 0) return -1;
        int LOG = __lg(mx) + 1;
        vector<int> v(m);
        vector<int> f(LOG);
        for (int i = 0; i < n; ++i) {
            if (i - k >= 0) {
                for (int bit = 0; bit < LOG; ++bit) if ((nums[i - k] >> bit) & 1) f[bit]--;
            }
            int x = 0;
            for (int bit = 0; bit < LOG; ++bit) if ((nums[i] >> bit) & 1) if (++f[bit] == k) x |= (1 << bit);
            if (i - k + 1 >= 0)
                v[i - k + 1] = x;
        }
        int ans = INT_MAX;
        vector<int> F(1 << LOG);
        for (auto x : v) F[x] = 1;
        for (int i = 0; i < LOG; ++i) for (int mask = 0; mask < (1 << LOG); ++mask) if ((mask >> i) & 1) {
            F[mask] += F[mask ^ (1 << i)];
        }
        
        for (int mask = 0; mask < (1 << LOG); ++mask) if (F[((1 << LOG) - 1) ^ mask] == 0)
            ans = min(ans, __builtin_popcount(mask));
        return ans == INT_MAX ? -1 : ans;
    }
};