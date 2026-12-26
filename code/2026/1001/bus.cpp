#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int n, m, q, vis[N], ans = 1e9;
vector<int> G[N], ro[N];
struct bus { int st, ed; } b[N];
void dfs(int u, int pre, int s, int e, int now, int step) {
    if(u == e) ans = min(ans, step);
    for(int v : G[u]) {
        if(v == pre) continue;
        if(u == 0 && v != s) continue;
        for(int t : ro[now]) if(t == v) dfs(v, u, s, e, now, step);
        for(int i = 1; i <= m; i++) {
            if(vis[i]) continue;
            for(int t : ro[i]) if(t == v) {
                vis[i] = 1;
                dfs(v, u, s, e, i, step + 1);
                vis[i] = 0;
            }
        }
    }
}


int got = 0;
void dfsr(int u, int pre, int i) {
    if(u == b[i].ed) {got = 1; return;}
    for(int v : G[u]) if(v != pre) {
        dfsr(v, u, i);
        if(got) ro[i].push_back(v);
    }
}

signed main() {
    freopen("bus.in", "r", stdin);
    freopen("bus.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> m >> q;
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for(int i = 1; i <= m; i++) {
        cin >> b[i].st >> b[i].ed;
        ro[i].push_back(b[i].st);
        dfsr(b[i].st, 0, i);
        got = 0;
    }
    for(int i = 1; i <= n; i++) G[0].push_back(i);
    for(int i = 1; i <= q; i++) {
        int s, e; cin >> s >> e;
        dfs(0, 0, s, e, 0, 0);
        cout << (ans == 1e9 ? -1 : ans) << '\n';
        ans = 1e9;
    }
    return 0;
}