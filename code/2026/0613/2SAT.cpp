
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 4 * 8e3 + 5;
int n, m, scc_cnt, dfn[N], low[N], tar_index, scc_color[N], tar_stack[N], top;
vector<int> tar_edge[N];
void tarjan(int u)
{
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;

    for (auto v : tar_edge[u])
        if (dfn[v] == 0) tarjan(v), low[u] = min(low[u], low[v]);
        else if (scc_color[v] == 0) low[u] = min(low[u], dfn[v]);

    if (dfn[u] == low[u]) {
        ++scc_cnt;
        int x; do { x = tar_stack[top--]; scc_color[x] = scc_cnt; } while (u != x);
    }
}
void work()
{
    for (int i = 1; i <= 2 * n; ++i)
        if (dfn[i] == 0) tarjan(i);

    for (int i = 1; i <= n; ++i)
        if (scc_color[i] == scc_color[i + n]) /* 无解 */
            cout << "NIE" << endl, exit(0);
    /* 有解,构造解 */
    for(int i = 1; i <= n; ++i)
        if(scc_color[i] < scc_color[i + n]) cout << i << endl;
    cout << endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin >> n >> m;
    n *= 2;
    for(int i = 1; i <= n / 2; i++) {
        int u = 2 * i - 1;
        int v = 2 * i;
        tar_edge[u + n].push_back(v);
        tar_edge[v + n].push_back(u);
        tar_edge[u].push_back(v + n);
        tar_edge[v].push_back(u + n);
    }
    for(int i = 1; i <= m; i++) {
        int a, b;
        cin >> a >> b;
        tar_edge[a].push_back(b + n); 
        tar_edge[b].push_back(a + n); 
    }
    work();

    return 0;
}
