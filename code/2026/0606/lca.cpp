#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 500010
#define M 40

int n, dep[N], f[N][M];
vector<int> edge[N];
void dfs(int u, int pre)
{
    f[u][0] = pre;
    dep[u] = dep[pre] + 1;
    for(int i = 1; i <= 30; i++) f[u][i] = f[f[u][i - 1]][i - 1];
    for(auto v : edge[u]) if(v != pre) dfs(v, u);
}

int lca(int x, int y)
{
    if(dep[x] > dep[y]) swap(x, y);
    for(int i = 30; i >= 0; i--)
        if(dep[f[y][i]] >= dep[x])
            y = f[y][i];
    if (y == x) return x;

    for(int i = 30; i >= 0; i--)
        if(f[y][i] != f[x][i])
            y = f[y][i], x = f[x][i];
    return f[x][0];
}
