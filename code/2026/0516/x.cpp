
#include <bits/stdc++.h>
using namespace std;

const int MAX = 5e5 + 5;
vector<pair<int, int>> qry[MAX];
int n, q, dfn, lpos[MAX], rpos[MAX], id[MAX], siz[MAX], son[MAX], val[MAX], ans[MAX], num[MAX], sum[MAX], dep[MAX];
int odd[MAX][30];
string s;
vector<int> edge[MAX];
void dfs1(int u, int pre)
{
    lpos[u] = ++dfn;
    id[dfn] = u;
    dep[u] = dep[pre] + 1;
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

void change(int x)
{
    int w = s[x] - 'a' + 1;
    (odd[dep[x]][w] == false) ? sum[dep[x]]++ : sum[dep[x]]--;
    odd[dep[x]][w] = !odd[dep[x]][w];
}
void dfs2(int u, int pre, bool keep)
{
    for(auto v : edge[u])
        if(v != pre && v != son[u]) dfs2(v, u, false);
    if(son[u]) dfs2(son[u], u, true);

    change(u);
    for(auto v : edge[u])
        if(v != pre && v != son[u])
            for(int i = lpos[v]; i <= rpos[v]; i++)
                change(id[i]);
    
    for(auto [k, idx] : qry[u]) ans[idx] = (sum[k] <= 1);
    if(!keep)
        for(int i = lpos[u]; i <= rpos[u]; i++)
            change(id[i]);
}

int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> n >> q;

    for(int i = 2; i <= n; i++)
    {
        int p; cin >> p;
        edge[p].push_back(i);
        edge[i].push_back(p);
    }
    cin >> s;
    s = ' ' + s;

    for(int i = 1; i <= q; i++)
    {
        int u, k; cin >> u >> k;
        qry[u].emplace_back(k, i);
    }
    dfs1(1, 0);
    
    dfs2(1, 0, false);
    for(int i = 1; i <= q; i++) cout << (ans[i] ? "Yes" : "No") << "\n";

    return 0;
}