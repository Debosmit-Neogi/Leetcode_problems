class Solution {
public:
    vector<int> parent, rank;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int px = find(x);
        int py = find(y);

        if (px == py) return;

        if (rank[px] < rank[py]) {
            swap(px, py);
        }

        parent[py] = px;

        if (rank[px] == rank[py]) {
            rank[px]++;
        }
    }

    string smallestStringWithSwaps(
        string s,
        vector<vector<int>>& pairs
    ) {
        int n = s.size();

        parent.resize(n);
        rank.assign(n, 0);

        iota(parent.begin(), parent.end(), 0);

        // Step 1: Build connected components
        for (auto& p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group indices by component
        unordered_map<int, vector<int>> components;

        for (int i = 0; i < n; i++) {
            components[find(i)].push_back(i);
        }

        // Step 3: Sort characters within each component
        for (auto& [root, indices] : components) {
            string chars;

            for (int idx : indices) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            // Step 4: Assign smallest characters to smallest indices
            sort(indices.begin(), indices.end());

            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};