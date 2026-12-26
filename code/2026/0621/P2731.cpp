
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 505;
vector<int> G[MAX];
int deg[MAX];
stack<int> st;

void dfs(int u) {
    while(!G[u].empty()) {
        int v = G[u][0];
        G[u].erase(G[u].begin());
        for (auto t = G[v].begin(); t != G[v].end(); ++t) 
            if(*t == u) { G[v].erase(t); break; }
        dfs(v);
    }
    st.push(u);
}

signed main()
{
    ios::sync_with_stdio(false);
    int m; cin >> m;
    for(int i = 1; i <= m; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
        deg[u]++, deg[v]++;
    }
    for(int i = 1; i <= 500; ++i) sort(G[i].begin(), G[i].end());
    int s = 1; int cnt_odd = 0;
    for(int i = 1; i <= 500; ++i) // 找奇点
        if (deg[i] & 1) {
            cnt_odd++;
            if (cnt_odd == 1) s = i;
        }

    if(cnt_odd == 0) // 无奇点则找最小的有度数点
        for(int i = 1; i <= 500; ++i)
            if(deg[i] > 0) { s = i; break; }
    dfs(s);
    while(!st.empty()) { cout << st.top() << endl; st.pop(); }
    return 0;
}