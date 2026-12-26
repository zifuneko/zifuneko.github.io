
#include<bits/stdc++.h>
using namespace std;

const int MAX = 3e5+5;
int n, m, low[MAX], dfn[MAX], tar_index, is_cnt[MAX];
struct Edge {int v, id;};
vector<Edge> edge[MAX];

void tarjan(int u, int e_id)
{
	dfn[u] = low[u] = ++tar_index;
	for(auto [v, id] : edge[u])
		if(dfn[v] == 0)
		{
			tarjan(v, id);
			low[u] = min(low[u], low[v]);
			if(low[v] > dfn[u]) is_cnt[id] = true;
		}
		else if(e_id != id) low[u] = min(low[u], dfn[v]);
}

void target()
{
	for(int i=1; i<=n; i++)
	    if(!dfn[i]) tarjan(i, 0);
}

int main()
{
	cin >> n >> m;
	for(int i=1; i<=m; i++)
	{
		int u, v;
		cin >> u >> v;
		edge[u].push_back({v, i});
		edge[v].push_back({u, i});
	}
	target();
	int ans=0;
	for(int i=1; i<=m; i++)
		if(is_cnt[i]) ans++;
	cout << ans;
	return 0;
}