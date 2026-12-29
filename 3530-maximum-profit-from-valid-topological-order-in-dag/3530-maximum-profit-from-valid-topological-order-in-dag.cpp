
class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges,
                        vector<int>& score) {

        int N = 1 << n;

        vector<int> prereq(n, 0);

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            prereq[v] |= (1 << u);
        }

        vector<long long> dp(N, LLONG_MIN);

        dp[0] = 0;

        for (int mask = 0; mask < N; mask++) {

            if (dp[mask] == LLONG_MIN)
                continue;

            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; v++) {

                // Already processed
                if (mask & (1 << v))
                    continue;

                // Check whether all prerequisites are processed
                if ((mask & prereq[v]) != prereq[v])
                    continue;

                int newMask = mask | (1 << v);

                long long profit =
                    dp[mask] + 1LL * score[v] * pos;

                dp[newMask] = max(dp[newMask], profit);
            }
        }

        return dp[N - 1];
    }
};
