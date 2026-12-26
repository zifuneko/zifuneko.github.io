
#include<bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;
const int M = 30;
int n, m, s, fa[N][M + 5], dep[N];
vector<int> G[N];
void dfs(int u, int pre) {
    dep[u] = dep[pre] + 1;
    fa[u][0] = pre;
    for(int i = 1; i <= M; i++) fa[u][i] = fa[fa[u][i - 1]][i - 1];
    for(int v : G[u]) if(v != pre) dfs(v, u);
}

int solve(int x, int y) {
    if(x == y) return x;
    if(dep[x] < dep[y]) swap(x, y);
    int h = dep[x] - dep[y];
    for(int i = 0; h; i++, h >>= 1) if(h & 1) x = fa[x][i];
    if(x == y) return x;
    for(int i = M; i >= 0; i--) if(fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i]; 
    return fa[x][0];
}

int main() {
    cin >> n >> m >> s;
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(s, 0);
    for(int i = 1; i <= m; i++) {
        int a, b; cin >> a >> b;
        cout << solve(a, b) << '\n';
    }
    return 0;
}
