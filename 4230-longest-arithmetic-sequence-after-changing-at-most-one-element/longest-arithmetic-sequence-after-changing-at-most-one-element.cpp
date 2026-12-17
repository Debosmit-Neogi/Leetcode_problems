class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<int> L(n, 1), R(n, 1);

        L[1] = 2;
        for (int i = 2; i < n; i++) {
            long long d1 = (long long)nums[i] - nums[i - 1];
            long long d2 = (long long)nums[i - 1] - nums[i - 2];
            L[i] = (d1 == d2) ? L[i - 1] + 1 : 2;
        }

        R[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--) {
            long long d1 = (long long)nums[i + 1] - nums[i];
            long long d2 = (long long)nums[i + 2] - nums[i + 1];
            R[i] = (d1 == d2) ? R[i + 1] + 1 : 2;
        }

        int ans = 0;
        for (int i = 0; i < n; i++) {
            ans = max(ans, max(L[i], R[i]));

            // Replace nums[i] to extend a neighbouring run
            if (i >= 1) ans = max(ans, L[i - 1] + 1);
            if (i + 1 < n) ans = max(ans, R[i + 1] + 1);

            // Replace nums[i] to bridge i-1 and i+1
            if (i >= 1 && i + 1 < n) {
                long long gap = (long long)nums[i + 1] - nums[i - 1];

                bool hasDl = L[i - 1] >= 2, hasDr = R[i + 1] >= 2;
                long long dl = hasDl ? (long long)nums[i - 1] - nums[i - 2] : 0;
                long long dr = hasDr ? (long long)nums[i + 2] - nums[i + 1] : 0;

                // nums[i-1] as a lone anchor + the whole right run
                if (hasDr && gap == 2 * dr)
                    ans = max(ans, R[i + 1] + 2);

                // the whole left run + nums[i+1] as a lone anchor
                if (hasDl && gap == 2 * dl)
                    ans = max(ans, L[i - 1] + 2);

                // both runs share the same difference
                if (hasDl && hasDr && dl == dr && gap == 2 * dl)
                    ans = max(ans, L[i - 1] + R[i + 1] + 1);
            }
        }
        return min(ans, n);
    }
};