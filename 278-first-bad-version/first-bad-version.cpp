// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int low = 1;
        int high = n;

        while (low < high) {
            int mid = low + (high - low) / 2;

            if (isBadVersion(mid)) {
                high = mid;       // mid could be the first bad one
            } else {
                low = mid + 1;    // first bad one is after mid
            }
        }

        return low;
    }
};