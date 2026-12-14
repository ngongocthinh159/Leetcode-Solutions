class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
        int n = s.size(), m = queries.size();
        vector<int> pref(n), suf(n);
        for (int i = 0; i < n; ++i) {
            pref[i] = (i - 1 >= 0 ? pref[i - 1] : 0) | (1 << (s[i] - 'a'));
        }
        for (int i = n - 1; i >= 0; --i) {
            suf[i] = (i + 1 < n ? suf[i + 1] : 0) | (1 << (s[i] - 'a'));
        }
        vector<int> ans(m, -1);
        for (int i = 0; i < m; ++i) {
            int l = queries[i][0] - 'a';
            int r = queries[i][1] - 'a';
            int mask = ((1 << (r + 1)) - 1) ^ ((1 << l) - 1);
            int low = -1, hi = n - 1;
            while (hi - low > 1) {
                int mid = low + (hi - low)/2;
                int cntp = __builtin_popcount(pref[mid] & mask);
                int cnts = __builtin_popcount(suf[mid + 1] & mask);
                if (cntp >= cnts)
                    hi = mid;
                else
                    low = mid;
            }
            if (hi != n - 1 && 
                (__builtin_popcount(pref[hi] & mask) == __builtin_popcount(suf[hi + 1] & mask)))
                ans[i] = hi;
        }
        return ans;
    }
};