#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;
int maximumweight(int n , vector<int>&edges){
    vector<int>weight(n,0);
    for(int i =0;i<n;i++){
        if(edges[i]!=-1){
            weight[edges[i]]+=i;
        }
    }
    int ans =0;
    for(int i=0;i<n;i++){
        if(weight[i]>weight[ans]){
            ans=i;
        }
    }
    return ans;
}
int main(){
    int n ;
    cin>>n;
    vector<int>edges(n);
    for(int i =0;i<n;i++){
        cin>>edges[i];
    }
    cout<<maximumweight(n,edges);
    return 0;
}
//1 2 3 4 6 3 - input  output = 3