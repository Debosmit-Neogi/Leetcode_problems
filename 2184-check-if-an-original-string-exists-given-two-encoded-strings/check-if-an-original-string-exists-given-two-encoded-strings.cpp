class Solution {
    string s1, s2;
    int n, m;
    // memo[i][j][diff + OFFSET]: -1 = unvisited, 0 = false, 1 = true
    vector<vector<vector<signed char>>> memo;
    static const int OFFSET = 1000;

    bool dp(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        signed char &res = memo[i][j][diff + OFFSET];
        if (res != -1) return res;

        if (diff == 0) {
            // Both next chars are letters: they must match
            if (i < n && j < m && isalpha(s1[i]) && s1[i] == s2[j]) {
                if (dp(i + 1, j + 1, 0)) return res = 1;
            }
            // s1 digit run
            if (i < n && isdigit(s1[i])) {
                int v = 0;
                for (int k = i; k < n && isdigit(s1[k]) && k - i < 3; ++k) {
                    v = v * 10 + (s1[k] - '0');
                    if (dp(k + 1, j, v)) return res = 1;
                }
            }
            // s2 digit run
            if (j < m && isdigit(s2[j])) {
                int v = 0;
                for (int k = j; k < m && isdigit(s2[k]) && k - j < 3; ++k) {
                    v = v * 10 + (s2[k] - '0');
                    if (dp(i, k + 1, -v)) return res = 1;
                }
            }
            return res = 0;
        }

        if (diff > 0) {
            // s1 is ahead, so s2 must advance
            if (j < m) {
                if (isalpha(s2[j])) {
                    return res = dp(i, j + 1, diff - 1);
                }
                int v = 0;
                for (int k = j; k < m && isdigit(s2[k]) && k - j < 3; ++k) {
                    v = v * 10 + (s2[k] - '0');
                    if (dp(i, k + 1, diff - v)) return res = 1;
                }
            }
            return res = 0;
        }

        // diff < 0: s2 is ahead, so s1 must advance
        if (i < n) {
            if (isalpha(s1[i])) {
                return res = dp(i + 1, j, diff + 1);
            }
            int v = 0;
            for (int k = i; k < n && isdigit(s1[k]) && k - i < 3; ++k) {
                v = v * 10 + (s1[k] - '0');
                if (dp(k + 1, j, diff + v)) return res = 1;
            }
        }
        return res = 0;
    }

public:
    bool possiblyEquals(string a, string b) {
        s1 = a; s2 = b;
        n = s1.size(); m = s2.size();
        memo.assign(n + 1, vector<vector<signed char>>(m + 1, vector<signed char>(2 * OFFSET + 1, -1)));
        return dp(0, 0, 0);
    }
};