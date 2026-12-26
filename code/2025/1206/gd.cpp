#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e6+5;
int n, m, dfn[MAX], low[MAX]; // low: 能到达的最小dfn序
int ebcc_cnt, tar_index, bcc_id[MAX], tar_stack[MAX], top;
struct Node {int v, id;};
vector<Node> tar_edge[MAX], edge[MAX];
vector<int> bcc[MAX];

void tarjan(int u, int e_id)
{
	low[u] = dfn[u] = ++tar_index;
	tar_stack[++top] = u; // 入栈

	for(auto [v, id] : edge[u])
		if(dfn[v] == 0) tarjan(v, id), low[u] = min(low[u], low[v]);
		else if(id != e_id) low[u] = min(low[u], dfn[v]);

	if(dfn[u] == low[u])
	{
		++ebcc_cnt;
		int x; do { x = tar_stack[top--]; bcc_id[x] = ebcc_cnt; }
		while(u != x);
	}
}

// tarjan 主体
void target() { for(int i=1; i<=n; i++) if(bcc_id[i] == 0) tarjan(i, i); }

signed main()
{
	cin >> n >> m;
	for(int i=1; i<=m; i++)
	{
		int u, v; cin >> u >> v;
		edge[u].push_back({v, i});
		edge[v].push_back({u, i});
	}
	target();
	cout << ebcc_cnt <<endl;
	for(int i=1; i<=n; i++)
		bcc[bcc_id[i]].push_back(i);
	for(int i=1; i<=ebcc_cnt; i++)
	{
		cout << bcc[i].size() << ' ';
		for(auto t : bcc[i]) cout << t << ' ';
		cout << endl;
	}

	return 0;
}
