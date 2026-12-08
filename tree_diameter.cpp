#include<bits/stdc++.h>
using namespace std;
#define int long long
unordered_map<int,vector<int>> adj;
using p=pair<int,int>;
p dfs(int node, int par){
    p ans={0,node};
    for(auto it:adj[node]){
        if(it!=par){
            p gg= dfs(it,node);
            if(gg.first> ans.first){
                ans=gg;
            }
        }
    }
    ans.first++;
    return ans;
}
int32_t main(){
    int n;
    cin>>n;
    for(int i=0;i<n-1;i++){
        int a,b;
        cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    p a= dfs(1,-1);
    p b= dfs(a.second,-1);
    cout<<b.first-1;
}