#define ll long long
class Solution {
public:
    vector<vector<array<int,2>>> g;
    vector<int> val;
    vector<int> pref;
    vector<ll> costToNode;
    ll ans = 0;
    const ll LINF = 1e15 + 5;
    array<ll,2> dfs(int u, int p) {
        pref[u] = (p == -1 ? 0 : pref[p]) ^ val[u];

        ll uCost0 = LINF, uCost1 = LINF;

        int mask = (val[u] == 0 || (__builtin_popcount(val[u]) % 2 == 0)) ? 0 : 1;

        if ((pref[u] == 0 || __builtin_popcount(pref[u]) % 2 == 0)) {
            uCost0 = min(uCost0, costToNode[u]);
        } else {
            uCost1 = min(uCost1, costToNode[u]);
        }

        auto add = [&](ll vCost0, ll vCost1) {
            if (mask == 0) {
                if (vCost0 != LINF && uCost0 != LINF)
                    ans = min(ans, vCost0 + uCost0 - 2ll * costToNode[u]);
                if (vCost1 != LINF && uCost1 != LINF)
                    ans = min(ans, vCost1 + uCost1 - 2ll * costToNode[u]);
            } else {
                if (vCost0 != LINF && uCost1 != LINF)
                    ans = min(ans, vCost0 + uCost1 - 2ll * costToNode[u]);
                if (vCost1 != LINF && uCost0 != LINF)
                    ans = min(ans, vCost1 + uCost0 - 2ll * costToNode[u]);
            }
            uCost0 = min(uCost0, vCost0);
            uCost1 = min(uCost1, vCost1);
        };

        for (auto [v, w] : g[u]) if (v != p) {
            costToNode[v] = costToNode[u] + w;
            auto [vCost0, vCost1] = dfs(v, u);
            add(vCost0, vCost1);
        }

        return {uCost0, uCost1};
    }
    int minActivationCost(vector<vector<int>>& edges, vector<int>& values) {
        int n = edges.size() + 1;
        g.resize(n);
        pref.resize(n);
        costToNode.resize(n);
        val = values;
        for (auto &e : edges) {
            g[e[0]].push_back({e[1], e[2]});
            g[e[1]].push_back({e[0], e[2]});
        }
        ans = LINF;
        dfs(0, -1);
        return ans >= LINF ? -1 : ans;
    }
};