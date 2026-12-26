
#include<bits/stdc++.h>
using namespace std;

const int MAX = 3e5+5;
int n, m, low[MAX], dfn[MAX], tar_index, is_cut[MAX], cut_num=0;
vector<int> edge[MAX];

void tarjan(int u, int root)
{
	dfn[u] = low[u] = ++tar_index;

	int son = 0;
	for(auto v : edge[u])
		if(dfn[v] == 0)
		{
			son++;
			tarjan(v, root);
			low[u] = min(low[u], low[v]);
			if(low[v] >= dfn[u] && u != root)
				cut_num += 1 - is_cut[u],
				is_cut[u] = true;
		}
		else low[u] = min(low[u], dfn[v]);
	if(son >= 2 && u == root) cut_num += 1 - is_cut[u], is_cut[u] = true;
}

void target()
{
	for(int i=1; i<=n; i++)
	    if(!dfn[i]) tarjan(i, i);
}

int main()
{
	cin >> n >> m;
	for(int i=1; i<=m; i++)
	{
		int u, v;
		cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	target();
	cout << cut_num << endl;
	for(int i=1; i<=m; i++)
		if(is_cut[i]) cout << i << ' ';

	return 0;
}