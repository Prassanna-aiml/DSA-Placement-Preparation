#include<iostream>
using namespace std;
int maximumweight(vector<int>edges,int cin1,int cin2){
    int n =edges.size();
    vector<int>dist1(n,-1),dist2(n,-1);
    auto calculate=[&](int start,vector<int>&d){
        int cur=start;
        int dd=0;
        while(cur!=-1&&d[cur]==-1){
            d[cur]=dd;
            dd=dd+1;
            cur=edges[cur];
        }
    };
    calculate(cin1,dist1);
    calculate(cin2,dist2);
    int ans=-1;
    int min =INT_MAX;
    for(int i=0;i<n;i++){
        if(dist1[i]!=-1&&dist2[i]!=-1){
            int curr = max(dist1[i],dist2[i]);
               if(curr<min){
                min=curr;
                ans=i;
               }
            }
        }
        return ans ;
}
int main(){
    int n ;
    cin>>n;
    vector<int>edges(n);
    for( int i=0;i<n;i++){
        cin>>edges[i];
    }
    int cin1, cin2;
    cin>>cin1>>cin2;
    cout<<maximumweight(edges,cin1,cin2)<<endl;
    return 0 ;
}