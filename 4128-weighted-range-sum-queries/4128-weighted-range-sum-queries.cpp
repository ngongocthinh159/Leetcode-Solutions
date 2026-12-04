#define ll long long
struct segtree {
    int n;
    vector<ll> nodes;
    vector<ll> lazy;
    segtree(vector<ll> &a) {
        n = a.size();
        nodes.resize(4*n);
        lazy.resize(4*n);
        build(1, 0, n - 1, a);
    }
    ll merge(ll l, ll r) {
        return l + r;
    }
    void build(int idx, int s, int e, vector<ll>&a) {
        if (s == e) {
            nodes[idx] = a[s];
            return;
        }
        int m = (s + e)/2;
        build(2*idx, s, m, a);
        build(2*idx + 1, m + 1, e, a);
        nodes[idx] = merge(nodes[2*idx], nodes[2*idx + 1]);
    }
    void apply(int idx, int s, int e, ll delta) {
        nodes[idx] += 1ll * (e - s + 1) * delta;
        lazy[idx] += delta;
    }
    void push_down(int idx, int s, int e) {
        if (lazy[idx]) {
            int m = (s + e)/2;
            apply(2*idx, s, m, lazy[idx]);
            apply(2*idx + 1, m + 1, e, lazy[idx]);
            lazy[idx] = 0;
        }
    }
    void update(int idx, int s, int e, int l, int r, ll delta) {
        if (s > r || l > e || s > e || l > r) return;
        if (l <= s && e <= r) {
            apply(idx, s, e, delta);
            return;
        }
        push_down(idx, s, e);
        int m = (s + e)/2;
        update(2*idx, s, m, l, r, delta);
        update(2*idx + 1, m + 1, e, l, r, delta);
        nodes[idx] = merge(nodes[2*idx], nodes[2*idx + 1]);
    }
    ll query(int idx, int s, int e, int l, int r) {
        if (s > r || l > e || s > e || l > r) return 0;
        if (l <= s && e <= r) return nodes[idx];
        push_down(idx, s, e);
        int m = (s + e)/2;
        return query(2*idx, s, m, l, r) + query(2*idx + 1, m + 1, e, l, r);
    }
};
class Solution {
public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        vector<ll> pref(n + 1);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + nums[i];
        segtree tree(pref);
        int m = queries.size();
        vector<ll> ans;
        auto S = [&](int r) -> ll {
            // cout << "11 " << tree.query(1, 0, n, r, r) << '\n';
            // cout << "22 " << tree.query(1, 0, n, 0, r - 1) << '\n';
            return 1ll * r * tree.query(1, 0, n, r, r) - tree.query(1, 0, n, 0, r - 1);
        };
        for (int i = 0; i < m; ++i) {
            if (queries[i][0] == 1) {
                int idx = queries[i][1] + 1;
                int val = queries[i][2];
                ll delta = -nums[idx - 1] + val;
                tree.update(1, 0, n, idx, n, delta);
                nums[idx - 1] = val;
            } else {
                int l = queries[i][1] + 1;
                int r = queries[i][2] + 1;
                // cout << l << ' ' << r << '\n';
                ll res = S(r);
                // cout << res << '\n';
                if (l - 1 >= 1) {
                    res -= S(l - 1) + 1ll * (l - 1) * (tree.query(1, 0, n, r, r) - tree.query(1, 0, n, l - 1, l - 1));
                }
                ans.push_back(res);
            }
        }
        return ans;
    }
};