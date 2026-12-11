class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        // pre[i]: chars of t consumed to match s[0..i-1] greedily from the left (-1 if impossible)
        vector<int> pre(n + 1, -1);
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;
            j++;
            pre[i + 1] = j;
        }

        // already a subsequence, no replacement needed
        if (pre[n] != -1) return true;

        // suf[i]: latest start index in t such that s[i..] matches in t[suf[i]..] (-1 if impossible)
        vector<int> suf(n + 1, -1);
        suf[n] = m;
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j;
            j--;
        }

        // replace s[i]: need a free slot in t between the prefix and the suffix
        for (int i = 0; i < n; i++) {
            if (pre[i] != -1 && suf[i + 1] != -1 && pre[i] < suf[i + 1]) {
                return true;
            }
        }
        return false;
    }
};