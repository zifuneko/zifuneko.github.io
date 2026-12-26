#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 1e5 + 5;
int n, m, cnt, fa[MAX], val[MAX];
vector<int> edge[MAX];
struct Edge { int u, v, w; } e[MAX];
int cmp(Edge a, Edge b) { return a.w < b.w; }
int find(int x) { return (x == fa[x]) ? x : (fa[x] = find(fa[x])); }

void kruskal_tree()
{
    for (int i = 1; i <= 2 * n - 1; ++i) fa[i] = i;
    sort(e + 1, e + 1 + m, cmp);

    cnt = n; // 当前点数量
    for (int i = 1; i <= m && cnt < 2 * n - 1; ++i)
        if (find(e[i].u) != find(e[i].v)) { // 不连通
            int x = find(e[i].u), y = find(e[i].v);
            fa[x] = fa[y] = ++cnt; // 新点
            val[cnt] = e[i].w; // 边权 -> 点权
            edge[cnt].push_back(x);
            edge[cnt].push_back(y);
        }
}

signed main()
{
    ios::sync_with_stdio(false);

    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> e[i].u >> e[i].v >> e[i].w;

    kruskal_tree();

    return 0;
}
