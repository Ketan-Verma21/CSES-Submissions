#include <bits/stdc++.h>
using namespace std;

constexpr int MOD = 1'000'000'007;

class Trie {
public:
    Trie* children[26];
    bool is_last;

    Trie() {
        for (int i = 0; i < 26; i++) {
            children[i] = nullptr;
        }
        is_last = false;
    }
};

void insert(Trie* root, const string& word) {
    Trie* temp = root;

    for (char c : word) {
        int index = c - 'a';
        if (temp->children[index] == nullptr) {
            temp->children[index] = new Trie();
        }
        temp = temp->children[index];
    }

    temp->is_last = true;
}

string s;
int m;
Trie* root;
vector<int> dp;

int solve(int i) {
    if (i == m) return 1;
    if (dp[i] != -1) return dp[i];

    Trie* temp = root;
    int ans = 0;

    for (int j = i; j < m; j++) {
        temp = temp->children[s[j] - 'a'];
        if (temp == nullptr) break;

        if (temp->is_last) {
            ans += solve(j + 1);
            if (ans >= MOD) ans -= MOD;
        }
    }

    return dp[i] = ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> s >> n;

    m = s.length();
    root = new Trie();

    for (int i = 0; i < n; i++) {
        string word;
        cin >> word;
        insert(root, word);
    }

    dp.assign(m, -1);
    cout << solve(0) << '\n';

    return 0;
}