
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> mp;

        // Store each number and its index
        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        // Apply all operations
        for (auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = mp[oldVal];

            // Update the array
            nums[idx] = newVal;

            // Update the hashmap
            mp[newVal] = idx;

            // Remove the old value
            mp.erase(oldVal);
        }

        return nums;
    }
};
