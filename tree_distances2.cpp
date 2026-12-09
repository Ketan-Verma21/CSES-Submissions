#include<bits/stdc++.h>
using namespace std;
#define int long long
unordered_map<int,vector<int>> adj;
vector<int> cnt;
vector<int> dist;
vector<int> ans;
using p= pair<int,int>;
p dfs(int node, int par){
    for(auto it:adj[node]){
        if(it!=par){
            p gg = dfs(it,node);
            cnt[node]+= gg.first;
            dist[node]+=(gg.second+cnt[it]); 
        }
    }
    return {cnt[node]+1,dist[node]+1};
}
int n;
void dfs2(int node, int par){
    for(auto it: adj[node]){
        if(it!=par){
            ans[it]= ans[node]-cnt[it] + (n-cnt[it])-2;
            dfs2(it,node);
        }
    }
}
int32_t main(){
    cin>>n;
    for(int i=0;i<n-1;i++){
        int a,b;
        cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    cnt.resize(n+1,0);
    dist.resize(n+1,0);
    ans.resize(n+1,0);
    dfs(1,-1);
    ans[1]=dist[1];
    dfs2(1,-1);
    for(int i=1;i<=n;i++){
        cout<<ans[i]<<" ";
    }
    cout<<endl;
    return 0;
}