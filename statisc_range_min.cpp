#include<bits/stdc++.h>
using namespace std;
#define int long long
class SegmentTree{
    vector<int> sg;
    vector<int> arr;
    void build(int l,int r, int i){
        if(l==r){
            sg[i]=arr[l];
            return ;
        }
        int mid= l+(r-l)/2;
        build(l,mid,2*i+1);
        build(mid+1,r,2*i+2);
        sg[i]=min(sg[2*i+1],sg[2*i+2]);
        return;
    }
    void _update(int l,int r, int i, int pos, int val){
        if(l==r){
            arr[pos]=val;
            sg[i]=val;
            return;
        }
        int mid= l+(r-l)/2;
        if(pos<=mid){
            _update(l,mid,2*i+1,pos,val);
        }
        else{
            _update(mid+1, r, 2*i+2, pos,val);
        }
        sg[i]=min(sg[2*i+1],sg[2*i+2]);
        return ;
    }

    int _query(int l,int r, int i, int ql, int qr){
        if(r< ql || qr<l){
            return LLONG_MAX;
        }
        if(l>=ql && r<=qr){return sg[i];}
        int mid= l+(r-l)/2;
        int left= _query(l,mid,2*i+1,ql,qr);
        int right= _query(mid+1,r,2*i+2,ql,qr);
        return min(left,right);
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
        return _query(0,arr.size()-1, 0,l,r);
    }
    void update(int pos, int val){
        _update(0,arr.size()-1,0,pos,val);
    }

};
int32_t main(){
    int n,q;
    cin>>n>>q;
    SegmentTree st(n);
    for(int i=0;i<q;i++){
        int a,b,c;
        cin>>a>>b>>c;
        if(a==1){
            st.update(b-1,c);
        }else{
            cout<<st.query(b-1,c-1)<<endl;
        }
    }

    return 0;
}