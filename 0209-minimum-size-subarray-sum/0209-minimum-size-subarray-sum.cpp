class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
    int l=0;
    int sum=0;
    int length=0;
    int maxlength=INT_MAX;
    for(int r=0;r<nums.size();r++){
        sum+=nums[r];
        while(sum>=target){
            length=r-l+1;
            maxlength=min(maxlength,length);
            sum-=nums[l];
            l++;
            
        }
        
    }
    if(maxlength==INT_MAX){return 0;}
    else{return maxlength;}
    }
      
};