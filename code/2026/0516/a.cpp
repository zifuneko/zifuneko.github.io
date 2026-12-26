
#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
vector<pair<int, int>> qry[MAX];
int n, q, dfn, lpos[MAX], rpos[MAX], id[MAX], siz[MAX], son[MAX], val[MAX], ans[MAX], num[MAX], sum[MAX];
vector<int> edge[MAX];
void dfs1(int u, int pre)
{
    lpos[u] = ++dfn;
    id[dfn] = u;
    siz[u] = 1;
    for(auto v : edge[u])
    {
        if(v == pre) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if(siz[v] > siz[son[u]]) son[u] = v;
    }
    rpos[u] = dfn;
}

void add(int x) { sum[++num[x]]++; }
void del(int x) { sum[num[x]--]--; }
void dfs2(int u, int pre, bool keep)
{
    for(auto v : edge[u])
        if(v != pre && v != son[u]) dfs2(v, u, false);
    if(son[u]) dfs2(son[u], u, true);

    add(val[u]);
    for(auto v : edge[u])
        if(v != pre && v != son[u])
            for(int i = lpos[v]; i <= rpos[v]; i++)
                add(val[id[i]]);
    
    for(auto [k, idx] : qry[u]) ans[idx] = sum[k];
    if(!keep)
        for(int i = lpos[u]; i <= rpos[u]; i++)
            del(val[id[i]]);
}

int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> q;
    for(int i = 1; i <= n; i++) cin >> val[i];
    for(int i = 1; i < n; i++)
    {
        int u, v; cin >> u >> v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    for(int i = 1; i <= q; i++)
    {
        int u, k; cin >> u >> k;
        qry[u].emplace_back(k, i);
    }
    dfs1(1, 0);
    dfs2(1, 0, false);
    for(int i = 1; i <= q; i++) cout << ans[i] << "\n";

    return 0;
}