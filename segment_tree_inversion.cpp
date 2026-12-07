#include<bits/stdc++.h>
using namespace std;
#define int long long
class SegmentTree{
    int n;
    vector<int> sg;
    vector<int> arr;
    void build(int l, int r, int i){
        if(l==r){
            sg[i]=arr[l];
            return;
        }
        int mid= l+(r-l)/2;
        build(l,mid,2*i+1);
        build(mid+1,r,2*i+2);
        sg[i]= sg[2*i+1]+sg[2*i+2];
        return;
    }
    void _update(int l,int r, int i, int pos){
        if(l==r){
            arr[pos]=1;
            sg[i]=1;
            return ;
        }
        int mid= l+(r-l)/2;
        if(pos<=mid){
            _update(l,mid,2*i+1,pos);
        }
        else{
            _update(mid+1,r,2*i+2,pos);
        }
        sg[i]= sg[2*i+1]+sg[2*i+2];
        return;

    }
    int _query(int l,int r, int i, int ql, int qr){
        // no match
        if(r<ql || l>qr){
            return 0;
        }
        // perfect match
        if(l>=ql && r<=qr){
            return sg[i];
        }
        int mid= l+(r-l)/2;
        int left= _query(l,mid,2*i+1,ql,qr);
        int right= _query(mid+1,r,2*i+2,ql,qr);
        return left+right;
    }
    public:
    SegmentTree(int n){
        this->n= n;
        arr.resize(n,0);
        sg.resize(4*n,0);
    }
    int query(int x){
        //converting 0 based indexing for x we are findinng [x-1+1,n-1] as if the numnber was x-1
        int ans= _query(0,n-1,0,x,n-1);
        // updating x-1 position
        _update(0,n-1,0,x-1);
        return ans;
    }
};
int32_t main(){
    int n;
    cin>>n;
    vector<int> nums(n);
    for(int i=0;i<n;i++){
        cin>>nums[i];
    }
    SegmentTree st(n);
    for(int i:nums){
        int ans= st.query(i);
        cout<<ans<<" ";
    }
    cout<<endl;
    
    return 0;
}