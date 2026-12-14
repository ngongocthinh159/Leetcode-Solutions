class Solution {
public:
    vector<pair<string,int>> getTransitions(string& nums, vector<int>& pre, vector<int>& cost) {
        vector<pair<string,int>> res;
        int m = pre.size();
        for (int i = 0; i < m; i++) {
            auto v = nums;
            reverse(v.begin(), v.begin() + pre[i]);
            res.push_back({v, cost[i]});
        }
        return res;
    }
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
        int n = nums.size();
        int N = (1 << n);
        unordered_map<string,int> dist;
        string s = "";
        for (int i = 0; i < n; ++i) s += nums[i] + '0';
        dist[s] = 0;
        auto cmp = [](pair<string,int>&a, pair<string,int>& b) {
            return b.second < a.second;
        };
        priority_queue<pair<string,int>,vector<pair<string,int>>,decltype(cmp)> q(cmp);
        q.push({s, 0});
        while (q.size()) {
            auto [u, w_u] = q.top();
            q.pop();
            if (!dist.count(u) || w_u > dist[u]) continue;
            for (auto [v, w_uv] : getTransitions(u, pre, cost)) {
                if (!dist.count(v) || w_u + w_uv < dist[v]) {
                    dist[v] = w_u + w_uv;
                    q.push({v, dist[v]});
                }
            }
        }
        sort(s.begin(), s.end());
        return dist.count(s) ? dist[s] : -1;
    }
};