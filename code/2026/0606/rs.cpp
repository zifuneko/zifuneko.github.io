#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 4e5 + 10;
int n, m, dfn[N], low[N], tar_index, tar_stack[N], wgh[N], top, cnt, num;
int val[N], x[N], y[N];
vector<int> tar_edge[N], rs_edge[N];
void rs_add(int x, int y) { rs_edge[x].push_back(y); rs_edge[y].push_back(x); }
void rs_tarjan(int u, int pre) {
    // 1 - n: 圆点；n + 1 - cnt: 方点
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;
    ++num; // 统计当前连通块的圆点数量
    for(auto v : tar_edge[u]) 
        if(v == pre) continue;
        else if(dfn[v] == 0) {
            rs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
            if(low[v] >= dfn[u]) { // 方点
                wgh[++cnt] = 0; // 方点权重初始为 0，后续根据方点连接的圆点数量更新
                do { rs_add(tar_stack[top], cnt); ++wgh[cnt]; } while(tar_stack[top--] != v);
                rs_add(u, cnt); ++wgh[cnt];
            }
        } else low[u] = min(low[u], dfn[v]);
}

int dep[N], sum[N], fa[N][25];
void dfs(int x, int f, int depth)
{
	dep[x] = dep[f] + 1;
    sum[x] = sum[f] + val[x];
	for(int i = 1; i <= 20; i++)
		fa[x][i] = fa[fa[x][i - 1]][i - 1];
		
	for(int i = 0; i < rs_edge[x].size(); i++)
	{
		int to = rs_edge[x][i];
		if(to != f)
			fa[to][0] = x,
			dfs(to, x, depth + 1);
	}
}

int up(int a, int h) {
	int i = 0; while(h) {
		if(h & 1) a = fa[a][i];
		h >>= 1; i++;
	}
	return a;
}

int lca(int a, int b) {
	if(dep[a] > dep[b]) a = up(a, dep[a]-dep[b]);
	else b = up(b, dep[b] - dep[a]);
	if(a == b) return a;
	for(int i = log2(dep[a]); i >= 0; i--)
		if(fa[a][i] != fa[b][i])
			a = fa[a][i],
			b = fa[b][i];
	return fa[a][0];
}


void get_rs() {
    cnt = n;
    for(int u = 1; u <= N; ++u) wgh[u] = -1;
    for(int i = 1; i <= n; ++i) 
        if(!dfn[i]) {
            num = 0, top = 0;
            rs_tarjan(i, 0);
        }
    dfs(1, 0, 0);
    for (int i = 1; i <= m; i++)
    {
        if (fa[x[i]][0] == fa[y[i]][0])
            val[fa[x[i]][0]] += rs_edge[fa[x[i]][0]].size() > 2;
        else if (fa[fa[x[i]][0]][0] == y[i])
            val[fa[x[i]][0]] += rs_edge[fa[x[i]][0]].size() > 2;
        else if (fa[fa[y[i]][0]][0] == x[i])
            val[fa[y[i]][0]] += rs_edge[fa[y[i]][0]].size() > 2;
    }
    dfs(1, 0, 0);
}

int cal(int x, int y) {
    int c = lca(x, y);
    return sum[x] + sum[y] - 2 * sum[c] + val[c];
}

signed main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int q;
    cin >> n >> m;
    for(int i = 1; i <= m; ++i) {
        cin >> x[i] >> y[i];
        tar_edge[x[i]].push_back(y[i]);
        tar_edge[y[i]].push_back(x[i]);
    }
    get_rs();
    cin >> q;
    while(q--) {
        int a, b;
        cin >> a >> b;
        cout << cal(a, b) << '\n';
    }
    return 0;
}
