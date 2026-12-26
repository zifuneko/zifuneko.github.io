#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, dep[N], f[N][25], val[N];
vector<int> edge[N];
void lca_dfs(int u, int pre)
{
    f[u][0] = pre;
    dep[u] = dep[pre] + 1;
    for(int i = 1; i <= 20; i++) f[u][i] = f[f[u][i - 1]][i - 1];
    for(auto v : edge[u]) if(v != pre) lca_dfs(v, u);
}

int lca(int x, int y)
{
    if(dep[x] > dep[y]) swap(x, y);
    for(int i = 20; i >= 0; i--)
        if(dep[f[y][i]] >= dep[x])
            y = f[y][i];
    if (y == x) return x;

    for(int i = 20; i >= 0; i--)
        if(f[y][i] != f[x][i])
            y = f[y][i], x = f[x][i];
    return f[x][0];
}

int ans = 0;
void dfs(int u, int pre) 
{
    for(int v : edge[u])
        if(v != pre)
            dfs(v, u), val[u] += val[v];
    ans = max(ans, val[u]);
}



int main()
{
    int n, k;
    cin >> n >> k;
    for(int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    lca_dfs(1, 0);
    for(int i = 1; i <= k; i++) {
        int s, t;
        cin >> s >> t;
        int l = lca(s, t);
        val[s] += 1;
        val[l] -= 1;
        val[t] += 1;
        val[f[l][0]] -= 1;
    }
    dfs(1, 0);
    cout << ans;
    return 0;
}