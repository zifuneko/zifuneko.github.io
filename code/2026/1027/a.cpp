#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e6 + 5;
vector<int> G[N];
int n, siz[N], dep, ans[N];
void dfs1(int u, int pre, int d) {
    dep += d; siz[u] = 1;
    for(int v : G[u]) if(v != pre)
        dfs1(v, u, d + 1), siz[u] += siz[v];
}

void dfs2(int u, int pre) {
    for(int v : G[u]) if(v != pre)
        ans[v] = ans[u] + n - 2 * siz[v], dfs2(v, u);
}

signed main() {
    ios::sync_with_stdio(false);
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs1(1, 0, 1);
    ans[1] = dep;
    dfs2(1, 0);
    int maxs = 0, num = 0;
    for(int i = 1; i <= n; i++)
        if(ans[i] > maxs) maxs = ans[i], num = i;
    cout << num;
    return 0;
}