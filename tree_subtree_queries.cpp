#include <bits/stdc++.h>
using namespace std;

#define int long long

vector<int> val;
vector<vector<int>> adj;
vector<int> in, out;
int timer = 0;

class SegmentTree {
    vector<int> arr;
    vector<int> sg;
    int n;

    void build(int left, int right, int index) {
        if (left == right) {
            sg[index] = arr[left];
            return;
        }

        int mid = left + (right - left) / 2;
        build(left, mid, 2 * index + 1);
        build(mid + 1, right, 2 * index + 2);
        sg[index] = sg[2 * index + 1] + sg[2 * index + 2];
    }

    void update(int left, int right, int index, int pos, int value) {
        if (left == right) {
            sg[index] = value;
            arr[pos] = value;
            return;
        }

        int mid = left + (right - left) / 2;
        if (pos <= mid) {
            update(left, mid, 2 * index + 1, pos, value);
        } else {
            update(mid + 1, right, 2 * index + 2, pos, value);
        }

        sg[index] = sg[2 * index + 1] + sg[2 * index + 2];
    }

    int query(int left, int right, int index, int ql, int qr) {
        if (right < ql || qr < left) {
            return 0;
        }

        if (ql <= left && right <= qr) {
            return sg[index];
        }

        int mid = left + (right - left) / 2;
        return query(left, mid, 2 * index + 1, ql, qr)
             + query(mid + 1, right, 2 * index + 2, ql, qr);
    }

public:
    SegmentTree(int size, const vector<int>& values) {
        n = size;
        arr = values;
        sg.resize(4 * n);
        build(0, n - 1, 0);
    }

    void update(int pos, int value) {
        update(0, n - 1, 0, pos, value);
    }

    int query(int left, int right) {
        return query(0, n - 1, 0, left, right);
    }
};

void buildEulerTour(int root) {
    // Each stack entry stores: node, parent, whether this is the exit step.
    stack<tuple<int, int, bool>> st;
    st.push({root, 0, false});

    while (!st.empty()) {
        auto [node, parent, exiting] = st.top();
        st.pop();

        if (exiting) {
            out[node] = timer;
            continue;
        }

        in[node] = timer++;

        st.push({node, parent, true});

        for (int i = (int)adj[node].size() - 1; i >= 0; i--) {
            int child = adj[node][i];
            if (child != parent) {
                st.push({child, node, false});
            }
        }
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    val.resize(n + 1);
    adj.resize(n + 1);
    in.resize(n + 1);
    out.resize(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> val[i];
    }

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    buildEulerTour(1);

    vector<int> arrForSegmentTree(n);
    for (int node = 1; node <= n; node++) {
        arrForSegmentTree[in[node]] = val[node];
    }

    SegmentTree st(n, arrForSegmentTree);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int node, newValue;
            cin >> node >> newValue;
            st.update(in[node], newValue);
        } else {
            int node;
            cin >> node;
            cout << st.query(in[node], out[node] - 1) << '\n';
        }
    }

    return 0;
}