class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        if (nums.size() == 1) return 1;
        vector<int> longestEnd(nums.size()), longestStart(nums.size());
        longestEnd[0] = 1;
        for (int i = 1; i < nums.size(); i++){
            if (nums[i] >= nums[i-1]) longestEnd[i] = longestEnd[i-1]+1;
            else longestEnd[i] = 1;
        }
        longestStart[nums.size()-1] = 1;
        for (int i = nums.size()-2; i >= 0; i--){
            if (nums[i] <= nums[i+1]) longestStart[i] = longestStart[i+1]+1;
            else longestStart[i] = 1;
        }
        int ans = 0;
        ans = longestStart[1] + 1;
        for (int i = 1; i < nums.size()-1; i++){
            if (nums[i-1] <= nums[i+1]){
                // can be joined by making nums[i] either nums[i-1] or nums[i+1]
                ans = max(ans, longestEnd[i-1] + longestStart[i+1]+1);
            } else ans = max({ans, longestEnd[i-1]+1, longestStart[i+1]+1});
        }
        ans = max(ans, longestEnd[nums.size()-2]+1);
        return ans;
    }
};