class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = lcm(la, lb);
        long long bc = lcm(lb, lc);
        long long ac = lcm(la, lc);
        long long abc = lcm(ab, lc);

        auto countUgly = [&](long long x) -> long long {
            return (x / la) + (x / lb) + (x / lc)
                 - (x / ab) - (x / bc) - (x / ac)
                 + (x / abc);
        };

        long long low = 1, high = 2000000000LL;
        while (low < high) {
            long long mid = low + (high - low) / 2;
            if (countUgly(mid) >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        return static_cast<int>(low);
    }
};