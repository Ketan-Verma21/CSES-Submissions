#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> segment_tree;
vector<int> arr;
void build(int l, int r, int i){
    if(l==r){
        segment_tree[i]=arr[l];
        return;
    }
    int mid= l+(r-l)/2;
    build(l,mid,2*i+1);
    build(mid+1, r, 2*i+2);
    segment_tree[i]= segment_tree[2*i+1]+ segment_tree[2*i+2];
    return ;

}
int query(int l, int r, int ql, int qr, int i){
    if(qr<l || r< ql){
        return 0;
    }
    if(l>= ql && r<= qr){
        return segment_tree[i];
    }
    int mid= l+(r-l)/2;
    int left= query(l,mid,ql,qr,2*i+1);
    int right= query(mid+1,r,ql,qr,2*i+2);
    return left+right;
}
void update(int l, int r, int i, int pos, int val){
    if(l==r){
            segment_tree[i]=val;
            arr[l]=val;
        return ;
    }
    int mid= l+(r-l)/2;
    if(pos<=mid){
        update(l,mid,2*i+1, pos, val);
    }
    else{
        update(mid+1, r, 2*i+2,pos,val);
    }
    segment_tree[i]= segment_tree[2*i+1]+ segment_tree[2*i+2];
    return ;
}
int32_t main(){
    int n,q;
    cin>>n>>q;
    arr.resize(n);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    segment_tree.resize(4*n);
    build(0,n-1,0);
    for(int i=0;i<q;i++){
        int a,b,c;
        cin>>a>>b>>c;
        if(a==1){
            update(0,n-1,0,b-1,c);
        }else{
            cout<<query(0,n-1,b-1,c-1,0)<<endl;
        }
    }
    

    return 0;
}