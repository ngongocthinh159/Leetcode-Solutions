class Solution {
public:
    string resultingString(string s) {
        vector<char> st;
        auto ok = [](int a, int b) -> bool {
            if (((a + 1) % 26 + 26) % 26 == b) return true;
            if (((a - 1) % 26 + 26) % 26 == b) return true;
            return false;
        };
        for (auto c : s) {
            st.push_back(c);
            while (st.size() >= 2 && ok(st[st.size() - 1] - 'a', st[st.size() - 2] - 'a')) {
                st.pop_back();
                st.pop_back();
            }
        }
        string res = "";
        for (auto x : st) res += x;
        return res;
    }
};