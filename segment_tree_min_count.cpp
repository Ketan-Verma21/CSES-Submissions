#include <bits/stdc++.h>
using namespace std;
#define int long long
using p = pair<int, int>;
class SegmentTree
{
    vector<p> sg;
    vector<int> arr;
    int n;
    p compute(p a, p b)
    {
        if (a.first < b.first)
        {
            return a;
        }
        else if (a.first > b.first)
        {
            return b;
        }
        else
        {
            return make_pair(a.first, b.second + a.second);
        }
    }
    void build(int l, int r, int i)
    {
        if (l == r)
        {
            sg[i] = {arr[l], 1};
            return;
        }
        int mid = l + (r - l) / 2;
        build(l, mid, 2 * i + 1);
        build(mid + 1, r, 2 * i + 2);
        p a = sg[2 * i + 1];
        p b = sg[2 * i + 2];
        sg[i] = compute(a, b);
        return;
    }
    void _update(int l, int r, int i, int pos, int val)
    {
        if (l == r)
        {
            arr[pos] = val;
            sg[i] = {val, 1};
            return;
        }
        int mid = l + (r - l) / 2;
        if (pos <= mid)
        {
            _update(l, mid, 2 * i + 1, pos, val);
        }
        else
        {
            _update(mid + 1, r, 2 * i + 2, pos, val);
        }
        p a = sg[2 * i + 1];
        p b = sg[2 * i + 2];
        sg[i] = compute(a, b);
        return;
    }
    p _query(int l, int r, int i, int ql, int qr)
    {
        // no match
        if (r < ql || l > qr)
        {
            return {LLONG_MAX, 0};
        }
        // fully match
        if (ql <= l && r <= qr)
        {
            return sg[i];
        }
        int mid = l + (r - l) / 2;
        p a = _query(l, mid, 2 * i + 1, ql, qr);
        p b = _query(mid + 1, r, 2 * i + 2, ql, qr);
        return compute(a, b);
    }

public:
    SegmentTree(int n)
    {
        this->n = n;
        arr.resize(n);
        for (int i = 0; i < n; i++)
        {
            cin >> arr[i];
        }
        sg.resize(4 * n);
        build(0, n - 1, 0);
    }
    void update(int pos, int val)
    {
        _update(0, n - 1, 0, pos, val);
    }
    p query(int l, int r)
    {
        return _query(0, n - 1, 0, l, r);
    }
};
int32_t main()
{
    int n, q;
    cin >> n >> q;
    SegmentTree st(n);
    vector<vector<int>> queries(q, vector<int>(3));
    for (int i = 0; i < q; i++)
    {
        cin >> queries[i][0] >> queries[i][1] >> queries[i][2];
    }
    for (int i = 0; i < q; i++)
    {
        int code = queries[i][0];
        int a = queries[i][1];
        int b = queries[i][2];
        if (code == 1)
        {
            st.update(a, b);
        }
        else
        {
            p res = st.query(a, b);
            cout << res.first << " " << res.second << endl;
        }
    }
    return 0;
}