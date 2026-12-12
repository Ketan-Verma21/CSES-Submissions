#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> buildLPS(const string& pattern) {
    int m = pattern.size();
    vector<int> lps(m, 0);

    int len = 0; 

    for (int i = 1; i < m; ++i) {
        while (len > 0 && pattern[i] != pattern[len]) {
            len = lps[len - 1];
        }

        if (pattern[i] == pattern[len]) {
            ++len;
        }

        lps[i] = len;
    }

    return lps;
}
int kmpSearch(const string& text, const string& pattern) {
    int matches=0;
    int n = text.size();
    int m = pattern.size();

    if (m == 0) {
        matches+= n+1;
        return matches;
    }

    vector<int> lps = buildLPS(pattern);
    int j = 0;

    for (int i = 0; i < n; ++i) {
        while (j > 0 && text[i] != pattern[j]) {
            j = lps[j - 1];
        }

        if (text[i] == pattern[j]) {
            ++j;
        }

        if (j == m) {
            matches++;
            j = lps[j - 1];
        }
    }

    return matches;
}
int32_t main(){
    string s;
    string p;
    cin>>s;
    cin>>p;
    int ans = kmpSearch(s,p);
    cout<< ans<<endl;
    return 0;
}