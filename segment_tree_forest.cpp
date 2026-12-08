#include<bits/stdc++.h>
using namespace std;
#define int long long
int32_t main(){
    int n,q;
    cin>>n>>q;
    vector<vector<int>> sum(n,vector<int>(n,0));
    vector<vector<char>> v(n,vector<char>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>v[i][j];
            if(v[i][j]=='*') sum[i][j]++;
        }
    }
    for(int i=0;i<n;i++){
        for(int j=1;j<n;j++){
            sum[i][j]=sum[i][j]+sum[i][j-1];
        }
    }
    for(int i=0;i<n;i++){
        for(int j=1;j<n;j++){
            sum[j][i]=sum[j][i]+sum[j-1][i];
        }
    }
   
    for(int i=0;i<q;i++){
        int x1,y1;
        int x2,y2;
        cin>>x1>>y1>>x2>>y2;
        x1--;x2--;y1--;y2--;
        int top =0;
        int right=0;
        int common=0;
        if(x1>0 && y1>0){
            common= sum[x1-1][y1-1];
            top= sum[x1-1][y2];
            right= sum[x2][y1-1];
        }else if(x1>0){
            top= sum[x1-1][y2];
        }
        else if(y1>0){
            right= sum[x2][y1-1];
        }
        cout<<(sum[x2][y2]-right-top+common)<<endl;

    }
    return 0;
}