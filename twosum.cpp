
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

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
