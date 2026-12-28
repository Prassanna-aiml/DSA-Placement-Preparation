class Solution {
public:
    int totalFruit(vector<int>& fruits) {
     int left=0;
     int count=0;
     int maxicount=0;
     unordered_map<int,int>mp;
     for(int right=0;right<fruits.size();right++){
        mp[fruits[right]]++;
        while(mp.size()>2){
            mp[fruits[left]]--;
            if(mp[fruits[left]]==0){mp.erase(fruits[left]);}
            left++;
            maxicount=max(maxicount,count);
        }
        count=right-left+1;
        maxicount=max(maxicount,count);
     } 
     return maxicount;  
    }
};