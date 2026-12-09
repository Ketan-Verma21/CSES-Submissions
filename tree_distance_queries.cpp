#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    int LOG = 1;
    while ((1LL << LOG) <= n) ++LOG;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> depth(n + 1);
    vector<vector<int>> par(n + 1, vector<int>(LOG));

    // Root the tree at node 1.
    vector<int> stack = {1};
    vector<bool> visited(n + 1);
    visited[1] = true;

    while (!stack.empty()) {
        int node = stack.back();
        stack.pop_back();

        for (int next : adj[node]) {
            if (visited[next]) continue;
            visited[next] = true;
            par[next][0] = node;
            depth[next] = depth[node] + 1;
            stack.push_back(next);
        }
    }

    for (int j = 1; j < LOG; ++j) {
        for (int node = 1; node <= n; ++node) {
            par[node][j] = par[par[node][j - 1]][j - 1];
        }
    }

    auto lift = [&](int node, int steps) {
        for (int j = 0; j < LOG; ++j) {
            if (steps & (1LL << j)) {
                node = par[node][j];
            }
        }
        return node;
    };

    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        a = lift(a, depth[a] - depth[b]);

        if (a == b) return a;

        for (int j = LOG - 1; j >= 0; --j) {
            if (par[a][j] != par[b][j]) {
                a = par[a][j];
                b = par[b][j];
            }
        }
        return par[a][0];
    };

    while (q--) {
        int a, b;
        cin >> a >> b;
        int ancestor = lca(a, b);
        cout << depth[a] + depth[b] - 2 * depth[ancestor] << '\n';
    }
}