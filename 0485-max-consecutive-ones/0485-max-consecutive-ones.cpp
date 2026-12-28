class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int j =0;
        int sum =0;
        int maxi=0;
       for(int i =0;i<nums.size();i++){
        if(nums[i]==1){
            sum++;
            maxi=max(maxi,sum);
        }
        if(nums[i]==0){
            sum=0;
        }
       }
       return  maxi;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna