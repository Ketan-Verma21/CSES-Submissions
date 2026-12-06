#include<bits/stdc++.h>
using namespace std;
#define int long long
class SegmentTree{
    vector<int> sg;
    vector<int> arr;
    void build(int l,int r, int i){
        if(l==r){
            sg[i]=arr[l];
            return;
        }
        int mid=l+(r-l)/2;
        build(l,mid,2*i+1);
        build(mid+1,r,2*i+2);
        sg[i]= sg[2*i+1]^sg[2*i+2];
    }
    int _query(int l, int r, int i, int ql, int qr){
        if(r<ql || l>qr){
            return 0;
        }
        if(l>=ql && r<=qr){
            return sg[i];
        }
        int mid= l+(r-l)/2;
        int left = _query(l,mid,2*i+1,ql,qr);
        int right= _query(mid+1,r,2*i+2,ql,qr);
        return left^right;
    }  
    public:      
    SegmentTree(int n){
        arr.resize(n);
        for(int i=0;i<n;i++){
            cin>>arr[i];
        }
        sg.resize(4*n);
        build(0,n-1,0);
    }
    int query(int l, int r){
        return _query(0,arr.size()-1,0,l,r);
    }
};
int32_t main(){
    int n,q;
    cin>>n>>q;
    SegmentTree st(n);
    for(int i=0;i<q;i++){
        int a,b;
        cin>>a>>b;
        cout<<st.query(a-1,b-1)<<endl;
    }
    return 0;
}