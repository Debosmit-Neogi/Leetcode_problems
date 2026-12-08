
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long totalSum = 0;
        long long prefixSum = 0;

        // Calculate sum of the entire array
        for (int num : nums) {
            totalSum += num;
        }

        long long minDiff = LLONG_MAX;
        int ans = 0;
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            prefixSum += nums[i];

            // Average of elements from index 0 to i
            long long leftAvg = prefixSum / (i + 1);

            // Average of elements from index i+1 to n-1
            long long rightSum = totalSum - prefixSum;

            // If there are no elements on the right, average is 0
            long long rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);

            // Calculate absolute difference
            long long diff = abs(leftAvg - rightAvg);

            // Update minimum difference
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};
