class Solution {
public:
    vector<int> simulateArray(vector<int>& nums, int k) {

        int n = nums.size();

        while(k--){
            vector<int> updated = nums;

            for(int i = 0; i < n; i++){
                if(i > 0){
                    updated[i] += nums[i] > nums[i - 1];
                }
                if(i < n-1){
                    updated[i] -= nums[i] <= nums[i + 1];
                }
            }
            nums = updated;
        }
        return nums;
    }
};