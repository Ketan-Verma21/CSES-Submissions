#include<bits/stdc++.h>
using namespace std;
#define int long long
class SegmentTree{
    vector<int> sg;
    vector<int> cord_comp;
    int n;
    void _update(int l,int r, int i, int pos, int val){
        if(l==r){
            sg[i]+=val;
            return;
        }
        int mid= l+(r-l)/2;
        if(pos<=mid){
            _update(l,mid,2*i+1,pos,val);
        }   
        else{
            _update(mid+1,r,2*i+2,pos,val);
        }
        sg[i]= sg[2*i+1]+sg[2*i+2];
        return ;
    }
    int _query(int l, int r, int i, int ql,int qr){
        // no match
        if(r<ql || l>qr){
            return 0;
        }
        // fully match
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
        this->n=n;
        sg.resize(4*n,0);
    }
    void setCordComp(set<int> &s){
        cord_comp.clear();
        cord_comp.insert(cord_comp.end(), s.begin(),s.end());
    }
    int query(int l,int r){
        l= newInd(l);
        r= newInd(r);
        return _query(0,n-1,0,l,r);
    }
    void update(int pos, int val){
        _update(0,n-1,0,pos,val);
    }
    int newInd(int x){
        int ind= lower_bound(cord_comp.begin(),cord_comp.end(),x)-cord_comp.begin();
        return ind;
    }

};
int32_t main(){
    int n,q;
    cin>>n>>q;
    vector<int> arr(n);
    set<int> gg;
    vector<tuple<char,int,int>> queries(q);
    int maxi=-1e9;
    for(int i=0;i<n;i++){
        cin>>arr[i];
        gg.insert(arr[i]);
    }
    for(int i=0;i<q;i++){
        char c;int a,b;
        cin>>c>>a>>b;
        queries[i]={c,a,b};
        gg.insert(a);
        gg.insert(b);
    }
    SegmentTree st(gg.size());
    st.setCordComp(gg);
    for(int i=0;i<n;i++){
        st.update(st.newInd(arr[i]),1);
    }
    gg.clear();
    for (int i = 0; i < q; ++i) {
    auto [c, a, b] = queries[i];

    if (c == '?') {
        cout << st.query(a, b) << '\n';
    } else {
        int index = a - 1; 
        st.update(st.newInd(arr[index]), -1);
        st.update(st.newInd(b), 1);            
        arr[index] = b;                      
    }
}

    
    
    

    return 0;
}