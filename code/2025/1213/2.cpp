#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e5+5;
vector<int> e[MAX];
int dep[MAX];

void dfs(int u, int d)
{
	dep[u] = d;
	for(auto v : e[u]) if(dep[v] == 0) dfs(v, d+1);
}

signed main()
{
	int n; cin >> n;
	for(int i=1; i<n; i++)
	{
		int u, v; cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 1);

	int ansB=0, ansW=0;
	for(int i=1; i<=n; i++)
		if(dep[i] % 2 == 0) ansB ++;
		else ansW ++;
	cout << ansB * ansW - n + 1;
	return 0;
}