#include<bits/stdc++.h>
using namespace std;

const int MAX = 5e5+5;
int n, m, s, fa[MAX][35], dep[MAX];
vector<int> e[MAX];

void dfs(int u, int f, int depth)
{
    fa[u][0] = f;
    dep[u] = depth;
    for(int i=1; i<=30; i++) 
        fa[u][i] = fa[fa[u][i-1]][i-1];

    for(auto i : e[u])
        if(i != f) dfs(i, u, depth+1);
}

int up(int x, int h)
{
    int i=0; //
    while(h)
    {
        if(h & 1) x = fa[x][i];
        h >>= 1;
        i++;
    }
    return x;
}

int LCA(int a, int b)
{
    if(dep[a] < dep[b]) swap(a, b);
    a = up(a, dep[a]-dep[b]);
    if(a == b) return a;//

    for(int i=30; i>=0; i--)
        if(fa[a][i] != fa[b][i])
            a = fa[a][i],
            b = fa[b][i];

    return fa[a][0];
}

int main()
{
    freopen("lca.in", "r", stdin);
    cin >> n >> m >> s;
    for(int i=1; i<n; i++)
    {
        int a, b; cin >> a >> b;
        e[a].push_back(b);
        e[b].push_back(a);
    }

    dfs(s, 0, 1);
    for(int i=1; i<=m; i++)
    {
        int a, b; cin >> a >> b;
        cout << LCA(a, b) << endl;
    }
}