#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

vector<vector<int>> threeSum(vector<int>& nums) {
    int n = nums.size();
    sort(nums.begin(),nums.end());
    set<vector<int>>st;

    for(int i =0;i<n;i++){
       int j=i+1;
       int k=n-1;

       while(j<k){
        if(nums[i]+nums[j]+nums[k]==0){
            vector<int>temp={nums[i],nums[j],nums[k]};
            //sort(nums.begin(),nums.end());
            st.insert(temp);
            k--;
            j++;
        }
        else if(nums[i]+nums[j]+nums[k]>0){k--;}
        else if(nums[i]+nums[j]+nums[k]<0){j++;}

       }
    }
    return vector<vector<int>>(st.begin(),st.end());
}



int main() {

    vector<int> nums = {-1, 0, 1, 2, -1, -4};

    vector<vector<int>> ans = threeSum(nums);

    cout << "Triplets are:" << endl;

    for(auto it : ans) {
        cout << "{ ";
        for(auto x : it) {
            cout << x << " ";
        }
        cout << "}" << endl;
    }

    return 0;
}