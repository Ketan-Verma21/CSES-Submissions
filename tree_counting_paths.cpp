#include <bits/stdc++.h>
using namespace std;

#define int long long

int LOG;
vector<vector<int>> adj;
vector<int> depth;
vector<vector<int>> parent;
vector<int> countPaths;
vector<int> order;

void buildTree(int root, int n) {
    stack<int> st;
    st.push(root);

    parent[root][0] = 0;
    depth[root] = 0;

    while (!st.empty()) {
        int node = st.top();
        st.pop();
        order.push_back(node);

        for (int child : adj[node]) {
            if (child == parent[node][0]) continue;

            parent[child][0] = node;
            depth[child] = depth[node] + 1;
            st.push(child);
        }
    }

    // Build the binary-lifting table.
    for (int j = 1; j < LOG; j++) {
        for (int node = 1; node <= n; node++) {
            parent[node][j] = parent[parent[node][j - 1]][j - 1];
        }
    }
}

int lift(int node, int distance) {
    for (int i = 0; i < LOG; i++) {
        if (distance & (1LL << i)) {
            node = parent[node][i];
        }
    }
    return node;
}

int lca(int a, int b) {
    if (depth[a] < depth[b]) {
        swap(a, b);
    }

    a = lift(a, depth[a] - depth[b]);

    if (a == b) return a;

    for (int i = LOG - 1; i >= 0; i--) {
        if (parent[a][i] != parent[b][i]) {
            a = parent[a][i];
            b = parent[b][i];
        }
    }

    return parent[a][0];
}

void addPath(int a, int b) {
    int common = lca(a, b);

    countPaths[a]++;
    countPaths[b]++;
    countPaths[common]--;
    countPaths[parent[common][0]]--;
}

void accumulateCounts() {
    for (int i = (int)order.size() - 1; i > 0; i--) {
        int node = order[i];
        countPaths[parent[node][0]] += countPaths[node];
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    LOG = (int)log2(n)+1;

    adj.resize(n + 1);
    depth.resize(n + 1);
    parent.assign(n + 1, vector<int>(LOG, 0));
    countPaths.assign(n + 1, 0);

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    buildTree(1, n);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        addPath(a, b);
    }

    accumulateCounts();

    for (int node = 1; node <= n; node++) {
        cout << countPaths[node] << " ";
    }
    cout << '\n';

    return 0;
}