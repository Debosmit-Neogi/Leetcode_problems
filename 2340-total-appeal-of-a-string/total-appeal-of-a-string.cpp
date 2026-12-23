class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);
        long long total = 0;
        int n = s.size();

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            total += (long long)(i - last[c]) * (n - i);
            last[c] = i;
        }
        return total;
    }
};