class Solution {
public:
    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {
        // Step 1: Assign a unique group to every ungrouped item
        int totalGroups = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // Step 2: Build the group graph and item graph
        vector<vector<int>> groupGraph(totalGroups);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(totalGroups, 0);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupItems(totalGroups);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                int prevGroup = group[prev];
                int currGroup = group[i];

                if (prevGroup == currGroup) {
                    // Dependency within the same group
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                } else {
                    // Dependency between different groups
                    groupGraph[prevGroup].push_back(currGroup);
                    groupIndegree[currGroup]++;
                }
            }
        }

        // Step 3: Topologically sort the groups
        queue<int> q;

        for (int g = 0; g < totalGroups; g++) {
            if (groupIndegree[g] == 0) {
                q.push(g);
            }
        }

        vector<int> groupOrder;

        while (!q.empty()) {
            int g = q.front();
            q.pop();

            groupOrder.push_back(g);

            for (int next : groupGraph[g]) {
                groupIndegree[next]--;

                if (groupIndegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        // Cycle in the group graph
        if (groupOrder.size() != totalGroups) {
            return {};
        }

        // Step 4: Topologically sort items within each group
        vector<int> result;

        for (int g : groupOrder) {
            queue<int> itemQ;

            for (int item : groupItems[g]) {
                if (itemIndegree[item] == 0) {
                    itemQ.push(item);
                }
            }

            int processed = 0;

            while (!itemQ.empty()) {
                int item = itemQ.front();
                itemQ.pop();

                result.push_back(item);
                processed++;

                for (int next : itemGraph[item]) {
                    itemIndegree[next]--;

                    if (itemIndegree[next] == 0) {
                        itemQ.push(next);
                    }
                }
            }

            // Cycle within this group
            if (processed != groupItems[g].size()) {
                return {};
            }
        }

        return result;
    }
};