
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 3e5 + 5;
vector<int> edge[MAX];
int n, m, cnt, dep[MAX], fa[MAX][30], f[MAX], val[MAX], dis[MAX];

struct Edge { int u, v, w; } e[MAX];
int cmp(Edge a, Edge b) { return a.w > b.w; }
int find(int x) { return (x == f[x]) ? x : (f[x] = find(f[x])); }
void kruskal_tree()
{
    for (int i = 1; i <= 2 * n - 1; ++i) f[i] = i;
    sort(e + 1, e + 1 + m, cmp);

    cnt = n; // 当前点数量
    for (int i = 1; i <= m && cnt < 2 * n - 1; ++i)
        if (find(e[i].u) != find(e[i].v)) { // 不连通
            int x = find(e[i].u), y = find(e[i].v);
            f[x] = f[y] = ++cnt; // 新点
            val[cnt] = e[i].w; // 边权 -> 点权
            edge[cnt].push_back(x);
            edge[cnt].push_back(y);
        }
}

void dfs(int u, int pre) {
    dep[u] = dep[pre] + 1;
    fa[u][0] = pre;
    for(int i = 1; i <= 20; i++) fa[u][i] = fa[fa[u][i - 1]][i - 1];
    for(int v : edge[u])
        if(v != pre) dfs(v, u);
}

int LCA(int a, int b) {
    if(dep[a] > dep[b]) swap(a, b); 
    for(int i = 20; i >= 0; i--)
        if(dep[fa[b][i]] >= dep[a]) b = fa[b][i];
    if(a == b) return a;
    for(int i = 20; i >= 0; i--)
        if(fa[a][i] != fa[b][i])
            a = fa[a][i], b = fa[b][i];
    return fa[a][0];
}

signed main() {
    ios::sync_with_stdio(false);
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int a, b, v;
        cin >> a >> b >> v;
        e[i] = {a, b, v};
    }
    kruskal_tree();
    for(int i = 1; i <= cnt; ++i) if(f[i] == i) dfs(i, 0);
    int q; cin >> q;
    while(q--) {
        int a, b;
        cin >> a >> b;
        if(find(a) != find(b)) cout << -1 << endl;
        else cout << val[LCA(a, b)] << endl;
    }
    return 0;
}