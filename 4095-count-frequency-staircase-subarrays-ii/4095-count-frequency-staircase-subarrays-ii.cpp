class Solution {
public:
    int countStaircase(vector<int>& nums) {
        int n = nums.size();
        auto v = nums;
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        unordered_map<int,int> toNumber;
        for (int i = 0; i < int(v.size()); ++i) toNumber[v[i]] = i;
        for (int i = 0; i < n; ++i) nums[i] = toNumber[nums[i]];
        int sz = v.size();
        vector<vector<int>> toIdxList(sz);
        for (int i = 0; i < n; ++i) toIdxList[nums[i]].push_back(i);
        vector<int> toIdxInList(sz);
        for (int x = 0; x < sz; ++x) toIdxInList[x] = toIdxList[x].size() - 1;
        set<pair<int,int>> S;
        vector<int> last(sz, n);
        int ans = 0;
        for (int i = n - 1; i >= 0; --i) {
            if (last[nums[i]] != n) S.erase({last[nums[i]], nums[i]});
            S.insert({i, nums[i]});

            int& j = toIdxInList[nums[i]];
            while (j > 0 && toIdxList[nums[i]][j] > i) j--;

            int firstBandIdx = n;
            int firstOkIdx = i;
            int k = 1;
            for (auto &p : S) {
                if (k * (k + 1) / 2 > (n - i)) break;
                int idx = p.first;
                int x = p.second;
                // firstBandIdx = min(firstBandIdx, 
                //     (toIdxInList[x] + k < toIdxList[x].size()) ? 
                //         toIdxList[x][toIdxInList[x] + k] : 
                //         n);
                firstOkIdx = max(firstOkIdx,
                    (toIdxInList[x] + (k - 1) < toIdxList[x].size()) ? 
                        toIdxList[x][toIdxInList[x] + (k - 1)] : 
                        n + 1);

                // if (firstOkIdx <= firstBandIdx && (firstOkIdx - i + 1 == k * (k + 1) / 2)) ans++;
                if ((firstOkIdx - i + 1 == k * (k + 1) / 2)) ans++;

                k++;
            }

            last[nums[i]] = i;
        }
        return ans;
    }
};