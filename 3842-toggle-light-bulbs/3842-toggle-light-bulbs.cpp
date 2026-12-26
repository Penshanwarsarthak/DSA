class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<bool> state(101, false);
        for (int b : bulbs) {
            state[b] = !state[b];
        }

        vector<int> ans;
        for (int b = 1; b <= 100; ++b) {
            if (state[b]) {
                ans.push_back(b);
            }
        }
        return ans;
    }
};