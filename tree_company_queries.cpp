#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<vector<int>> par;
int query(int val, int anc){
 
    for(int i=0;i<30;i++){
        if(anc & 1LL<<i){
            val= par[val][i];
        }
    }
    return val==0 ? -1: val;
}
int32_t main(){
    int n,q;
    cin>>n>>q;
    par.resize(n+1,vector<int>(30,0));
    for(int i=2;i<=n;i++){
        int a;
        cin>>a;
        par[i][0]=a;
    }
    for(int j=1;j<30;j++){
        for(int i=1;i<=n;i++){
            par[i][j]= par[par[i][j-1]][j-1];
        }
    }
    for(int i=0;i<q;i++){
        int a,b;
        cin>>a>>b;
        cout<<query(a,b)<<endl;
    }

    return 0;
}