class Solution {
public:
    int numSubarrayProductLessThanK(vector<int>& nums, int k) {
        int count =0;
        long long sum=1;
        int left=0;
        if(k<=1){return 0;}
        for(int right=0;right<nums.size();right++){
            
            sum*=nums[right];
            while(sum>=k){
               sum /= nums[left];
               left++;
            }
            count+=right-left+1;
        }
        return count;
    }
};