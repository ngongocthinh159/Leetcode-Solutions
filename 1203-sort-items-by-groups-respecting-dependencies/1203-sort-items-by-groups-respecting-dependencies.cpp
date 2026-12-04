class Solution {
public:
    vector<vector<int>> g;
    vector<vector<int>> g2;
    vector<int> itemToGroupId;
    vector<int> groupToGroupId;
    vector<int> color;
    vector<int> visGroup;
    vector<int> visItem;
    
    vector<vector<int>> groupIdToList;
    vector<int> groupOrder;
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        g.resize(n);
        itemToGroupId.resize(n);
        groupToGroupId.assign(n, -1);
        color.resize(n);
        visGroup.resize(n);
        visItem.resize(n);
        int gid = 0;
        
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) itemToGroupId[i] = gid++;
            else {
                if (groupToGroupId[group[i]] != -1) {
                    itemToGroupId[i] = groupToGroupId[group[i]];
                } else {
                    groupToGroupId[group[i]] = gid;
                    itemToGroupId[i] = gid;
                    gid++;
                }
            }
        }
        groupIdToList.resize(gid);
        g2.resize(gid);

        for (int i = 0; i < n; ++i) {
            for (auto v : beforeItems[i]) {
                if (itemToGroupId[i] == itemToGroupId[v])
                    g[i].push_back(v);
                else
                    g2[itemToGroupId[i]].push_back(itemToGroupId[v]);
            }
        }
        for (int i = 0; i < n; ++i) if (color[i] == 0) {
            bool ok = true;
            dfs(i, ok);
            if (!ok) return {};
        }
        for (int i = 0; i < n; ++i) color[i] = 0;
        for (int i = 0; i < gid; ++i) if (color[i] == 0) {
            bool ok = true;
            dfs2(i, ok);
            if (!ok) return {};
        }
        for (int i = 0; i < gid; ++i) if (!visGroup[i]) groupOrder.push_back(i);
        for (int i = 0; i < n; ++i) if (!visItem[i]) groupIdToList[itemToGroupId[i]].push_back(i);
        vector<int> res;
        for (auto _gid : groupOrder)
            for (auto v : groupIdToList[_gid]) res.push_back(v);
        return res;
    }
    void dfs(int u, bool& ok) {
        color[u] = 1;
        for (auto v : g[u]) {
            if (color[v] == 1) {
                ok = false;
                return;
            } else if (color[v] == 0) dfs(v, ok);
        }
        groupIdToList[itemToGroupId[u]].push_back(u);
        visItem[u] = 1;
        color[u] = 2;
    }
    void dfs2(int gu, bool& ok) {
        color[gu] = 1;

        for (auto gv : g2[gu]) {
            if (color[gv] == 1) {
                ok = false;
                return;
            } else if (color[gv] == 0) dfs2(gv, ok);
        }
        groupOrder.push_back(gu);
        visGroup[gu] = 1;
        color[gu] = 2;
    }
};