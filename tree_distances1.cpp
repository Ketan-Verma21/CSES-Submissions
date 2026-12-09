#include<bits/stdc++.h>
using namespace std;
#define int long long
unordered_map<int,vector<int>> adj;
vector<int> dist;
using p= pair<int,int>;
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
int maxi_node;
void dfs2(int node, int par, int d){
    dist[node] = max(dist[node],d);
    if(dist[node]>dist[maxi_node]){
        maxi_node=node;
    };
    for(auto it:adj[node]){
        if(it!=par){
            dfs2(it,node,d+1);
        }
    }
    return ;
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
    dist.resize(n+1,-1e9);
    p first_end= dfs(1,-1);
    maxi_node= first_end.second;
    // cout<<maxi_node<<endl;
    dfs2(maxi_node,-1,0);
    // cout<<maxi_node<<endl;
    dfs2(maxi_node,-1,0);
    for(int i=1;i<=n;i++){
        cout<<dist[i]<<" ";
    }
    cout<<endl;
    return 0;
}