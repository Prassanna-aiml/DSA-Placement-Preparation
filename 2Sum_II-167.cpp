#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
       int right =nums.size()-1;
       int i =0;
       while(i<right){
         if(nums[i]+nums[right]==target){
            return {i+1,right+1};
         }
         else if(nums[i]+nums[right] < target){
            i++;
         }
         else{
            right--;
         }
       }
       
       return {};
        
    }
};
int main() {

    vector<int> nums = {2, 7, 11, 15};
    int target = 9;

    Solution obj;

    vector<int> result = obj.twoSum(nums, target);

    if(!result.empty()) {
        cout << "[" << result[0] << ", " << result[1] << "]" << endl;
    }
    else {
        cout << "No solution found" << endl;
    }

    return 0;
}