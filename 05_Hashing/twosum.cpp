
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// so here we will not be able to solve this in the format of two pointers ( bcs the array is not sorted ) with the left and right pointers in start and end,

// we create a unordered map and store the elements in them and check of the presence of target , here the values can't be same numbers 
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {

        int n = nums.size();
        unordered_map<int,int> mp;

        for(int i = 0; i < n; i++) {

            int k = target - nums[i];

            if(mp.find(k) != mp.end()) {
                return {i, mp[k]};
            }

            mp[nums[i]] = i;
        }

        return {};
    }
};

int main() {

    vector<int> nums = {2, 7, 11, 15};
    int target = 13;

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
