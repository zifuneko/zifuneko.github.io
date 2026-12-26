#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e6 + 5;
int n, m, s, 
    st[MAX][30], val[MAX], lb[MAX], 
    cnt = 0, eul[MAX],  in[MAX], dep[MAX];
vector<int> G[MAX];

void dfs(int u, int pre, int d) {
    eul[++cnt] = u;
    in[u] = cnt; 
    dep[cnt] = d;
    for(int v : G[u]) 
        if(v != pre) {
            dfs(v, u, d + 1);
            eul[++cnt] = u;
            dep[cnt] = d;
        }
}

void init() {
    for(int i = 1; i <= cnt; i++) st[i][0] = i;

    for(int j = 1; (1 << j) <= cnt; j++)
        for(int i = 1; i + (1 << j) - 1 <= cnt; i++)
            if(dep[st[i][j - 1]] < dep[st[i + (1 << (j - 1))][j - 1]])
                st[i][j] = st[i][j - 1];
            else st[i][j] = st[i + (1 << (j - 1))][j - 1];
}

void preLog() { lb[1] = 0; lb[2] = 1; for(int i = 3; i < MAX; i++) lb[i] = lb[i / 2] + 1; }
int query(int l, int r) {
    int k = lb[r - l + 1];
    return (dep[st[l][k]] < dep[st[r - (1 << k) + 1][k]] ? st[l][k] : st[r - (1 << k) + 1][k]);
}
int lca(int a, int b) {
    int l = in[a], r = in[b];
    if(l > r) swap(l, r);
    return eul[query(l, r)];
}

signed main() {
    cin >> n >> m >> s;
    for(int i = 1; i < n; i++) {
        int x, y; cin >> x >> y;
        G[x].push_back(y);
        G[y].push_back(x);
    } 
    dfs(s, 0, 0);
    preLog(); init();
    while(m--) {
        int a, b; cin >> a >> b;
        cout << lca(a, b) << endl;
    }
    return 0;
}