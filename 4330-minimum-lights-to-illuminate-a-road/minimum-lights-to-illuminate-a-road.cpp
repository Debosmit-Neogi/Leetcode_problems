class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0, active = 0;
        int coveredUntil = -1;  // rightmost position lit by new bulbs

        for (int i = 0; i < n; i++) {
            active += diff[i];
            if (active == 0 && i > coveredUntil) {
                ans++;
                coveredUntil = i + 2;
            }
        }
        return ans;
    }
};