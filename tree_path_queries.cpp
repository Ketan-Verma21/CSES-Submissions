#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> val;
unordered_map<int,vector<int>> adj;

int32_t main(){
    int n,q;
    cin>>n>>q;
    val.resize(n+1);
    for(int i=1;i<=n;i++){
        cin>>val[i];
    }
    for(int i=0;i<n-1;i++){
        int a,b;
        cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for(int i=0;i<q;i++){
        int type;
        cin>>type;
        if(type==1){
            int node, val;
            cin>>node>>val;
        }else{
            int c;
            cin>>c;

        }
    }

    return 0;
}