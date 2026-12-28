class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
       int n =nums.size();
       int zero=0;
       int maxicount=0;
       int left =0;
       for(int right =0;right<n;right++){
        if(nums[right]==0){
            zero++;
        }
        while(zero>k){
            if(nums[left]==0){
                zero--;
            }
            left++;
        }
        maxicount=max(maxicount,right-left+1);
       }
       return maxicount;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna