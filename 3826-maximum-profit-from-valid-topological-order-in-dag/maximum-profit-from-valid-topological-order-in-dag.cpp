class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);
        for (auto& e : edges) pre[e[1]] |= 1 << e[0];

        int full = (1 << n) - 1;
        vector<int> dp(1 << n, -1);   // -1 = unreachable subset
        dp[0] = 0;

        for (int mask = 0; mask < full; ++mask) {
            if (dp[mask] < 0) continue;
            int pos = __builtin_popcount(mask) + 1;

            // iterate only over nodes not yet placed
            for (int rem = full ^ mask; rem; rem &= rem - 1) {
                int i = __builtin_ctz(rem);
                if ((pre[i] & mask) != pre[i]) continue;
                int next = mask | (1 << i);
                dp[next] = max(dp[next], dp[mask] + score[i] * pos);
            }
        }
        return dp[full];
    }
};