class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        int n =nums.size();
        long long  maxisum = 0;
        long long  sum=0;
        unordered_map<int,int>mp;
        for(int i=0;i<k;i++){
            mp[nums[i]]++;
            sum+=nums[i];
        }
        if(mp.size()==k){
        maxisum=max(maxisum,sum);}
        int left = 0;
        int right = k;
        for( int right =k;right<n;right++){
            sum-=nums[left];
            mp[nums[left]]--;
            if(mp[nums[left]] == 0) {
                mp.erase(nums[left]);
            }
            sum+=nums[right];
            mp[nums[right]]++;
            if(mp.size()==k){
                maxisum=max(maxisum,sum);
            }
            left++;
        }
        return maxisum;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna