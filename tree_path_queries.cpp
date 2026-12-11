#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> val;
unordered_map<int,vector<int>> adj;
vector<int> in, out;
int timer=0;
void dfs(int node, int par){
    in[node]=timer++;
    for(auto it:adj[node]){
        if(it!=par){
            dfs(it,node);
        }
    }
    out[node]=timer++;
    return ;
}
class SegmentTree{
    vector<int> arr;
    vector<int> sg;
    int n;
    void _build(int l,int r,int i){
        if(l==r){
            sg[i]=arr[l];
            return ;
        }
        int mid= l+(r-l)/2;
        _build(l,mid,2*i+1);
        _build(mid+1,r,2*i+2);
        sg[i]= sg[2*i+1]+ sg[2*i+2];
        return ;
    }
    int _query(int l, int r, int i, int ql, int qr){
        if(r<ql || qr<l){
            return 0;
        }
        if(ql<= l && qr>=r){
            return sg[i];
        }
        int mid= l+(r-l)/2;
        int left = _query(l,mid,2*i+1,ql,qr);
        int right= _query(mid+1,r,2*i+2,ql,qr);
        return left+right;
    }
    void _update(int l, int r, int i, int pos, int val){
        if(l==r){
            arr[pos]=val;
            sg[i]=val;
            return ;
        }
        int mid = l+(r-l)/2;
        if(pos<=mid){
            _update(l,mid,2*i+1,pos,val);
        }else{
            _update(mid+1,r,2*i+2,pos,val);
        }
        sg[i]= sg[2*i+1]+ sg[2*i+2];
        return ;
    }
    void copy(vector<int> &gg){
        for(int i=0;i<n;i++){
            arr[i]=gg[i];
        }
    }
    public:
    SegmentTree(int nn, vector<int> &gg){
        nn=2*nn;
        arr.resize(nn);
        sg.resize(4*nn);
        this->n=nn;
        copy(gg);
        _build(0,nn-1,0);
    }
    int query(int l, int r){
        return _query(0,n-1,0,l,r);
    }
    void update(int pos, int val){
        _update(0,n-1,0,pos,val);
    }

};
int32_t main(){
    int n,q;
    cin>>n>>q;
    in.resize(n+1);
    out.resize(n+1);
    val.resize(n+1);
    vector<int> arr_for_sg(2*(n));
    for(int i=1;i<=n;i++){
        cin>>val[i];
    }
    for(int i=0;i<n-1;i++){
        int a,b;
        cin>>a>>b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1,0);
    for(int i=1;i<=n;i++){
        arr_for_sg[in[i]]=val[i];
        arr_for_sg[out[i]]=-val[i];
    }
    SegmentTree st(n,arr_for_sg);
    for(int i=0;i<q;i++){
        int type;
        cin>>type;
        if(type==1){
            int node, newval;
            cin>>node>>newval;
            val[node]=newval;
            st.update(in[node], newval);
            st.update(out[node],-newval);
        }else{
            int c;
            cin>>c;
            int ans=st.query(in[1], in[c]);
            cout<<ans<<endl;
        }
    }

    return 0;
}