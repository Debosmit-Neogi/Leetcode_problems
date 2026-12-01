
class Solution {
private:
    long long lcm(long long x, long long y) {
        return (x / gcd(x, y)) * y;
    }

    long long countUgly(long long x, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);

        return (x / a) + (x / b) + (x / c)
             - (x / ab) - (x / bc) - (x / ac)
             + (x / abc);
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long low = 1;
        long long high = 2e9;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            if (countUgly(mid, a, b, c) >= n) {
                high = mid;
            } 
            else {
                low = mid + 1;
            }
        }

        return low;
    }
};
