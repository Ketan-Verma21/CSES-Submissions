#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> colors;
unordered_map<int,vector<int>> adj;
vector<set<int>> s;
vector<int> ans;
void dfs(int node, int par){
    s[node].insert(colors[node]);
    for(auto it:adj[node]){
        if(it!=par){
            dfs(it,node);
            if(s[it].size()> s[node].size()){
                swap(s[it],s[node]);
            }
            for(auto x: s[it]){
                s[node].insert(x);
            }
        }
    }
    ans[node]= s[node].size();
    return ;
}
int32_t main(){
    int n;
    cin>>n;
    colors.resize(n+1);
    s.resize(n+1);
    ans.resize(n+1);
    for(int i=1;i<=n;i++){
        cin>>colors[i];
    }
    for(int i=0;i<n-1;i++){
        int a,b;
        cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1,0);
    for(int i=1;i<=n;i++){
        cout<<ans[i]<<" ";
    }
    cout<<endl;
    return 0;
}