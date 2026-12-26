
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 30 + 5;
vector<string> G[MAX];
stack<string> st;
int in[MAX], out[MAX];

void dfs(int u) {
    while(!G[u].empty()) {
        string s = G[u][0];
        G[u].erase(G[u].begin());
        dfs(s.back() - 'a');
        st.push(s);
    }
}

signed main()
{
    ios::sync_with_stdio(false);
    int n; cin >> n;
    vector<string> w(n);
    for(int i = 0; i < n; i++) cin >> w[i];
    sort(w.begin(), w.end());
    for(string s : w) {
        int u = s[0] - 'a';
        int v = s.back() - 'a';
        G[u].push_back(s);
        out[u]++;
        in[v]++;
    }
    int cntp = 0, cntn = 0, flag = 1, s = 0;
    for(int i = 0; i < 26; i++) {
        int d = out[i] - in[i];
        if(d == 1) { cntp++, s = i; }
        else if(d == -1) cntn++;
        else if(d != 0) flag = 0;
    }
    if(!((cntp == 1 && cntn == 1) || (cntp == 0 && cntn == 0))) flag = 0;
    if(!flag) { cout << "***"; return 0; }
    if(cntp == 0)
        for(int i = 0; i < 26; i++)
            if(out[i] > 0) {
                s = i;
                break;
            }
    dfs(s);
    if(st.size() != n) { cout << "***"; return 0; }
    cout << st.top();
    st.pop();
    while (!st.empty()) {
        cout << "." << st.top();
        st.pop();
    }
    return 0;
}