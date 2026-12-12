#include <algorithm>
#include <cmath>
#include <vector>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long m1 = 0, m2 = 0;
        for (int x : nums) {
            long long ax = llabs(static_cast<long long>(x));
            if (ax >= m1) {
                m2 = m1;
                m1 = ax;
            } else if (ax > m2) {
                m2 = ax;
            }
        }
        return m1 * m2 * 100000LL;
    }
};