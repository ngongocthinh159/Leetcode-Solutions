class Solution {
public:
    long long countConsistent(vector<int>& nums) {
        auto OPER = [&](int i, int j) {
            return !((nums[i] & nums[j]) == nums[j]);
        };
        int n = nums.size();
        long long ans = 0;
        vector<int> st, st1;
        vector<int> L(n, -1), R(n, n), L1(n, -1), R1(n, n);
        for (int i = n - 1; i >= 0; --i) {
            while (st.size() && OPER(i, st.back())) {
                L[st.back()] = i;
                st.pop_back();
            }
            st.push_back(i);
            while (st1.size() && nums[i] <= nums[st1.back()]) {
                L1[st1.back()] = i;
                st1.pop_back();
            }
            st1.push_back(i);
        }
        st.clear();
        st1.clear();
        for (int i = 0; i < n; ++i) {
            while (st.size() && OPER(i, st.back())) {
                R[st.back()] = i;
                st.pop_back();
            }
            st.push_back(i);
            while (st1.size() && nums[i] < nums[st1.back()]) {
                R1[st1.back()] = i;
                st1.pop_back();
            }
            st1.push_back(i);
        }
        for (int i = 0; i < n; ++i) {
            int l = 1 + max(L[i], L1[i]);
            int r = min(R[i], R1[i]) - 1;

            ans += 1ll * (i - l + 1) * (r - i + 1);
        }

        return ans;
    }
};