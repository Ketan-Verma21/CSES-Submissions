#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> cnt;
unordered_map<int,vector<int>> adj;
int dfs(int node){
    for(auto it:adj[node]){
        cnt[node]+=dfs(it);
    }
    return cnt[node]+1;
}
int32_t main(){
    int n;
    cin>>n;
    
    for(int i=2;i<=n;i++){
        int a;
        cin>>a;
        adj[a].push_back(i);
    }
    cnt.resize(n+1,0);
    dfs(1);
    for(int i=1;i<=n;i++){
        cout<<cnt[i]<<" ";
    }
    cout<<endl;
    return 0;
}