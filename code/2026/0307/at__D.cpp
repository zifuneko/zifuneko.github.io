#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e5 + 5;
map<int, int> cnt;
vector<int> d[MAX];
int ans[MAX], a[MAX], feas = 0; // feasibility

void dfs(int u, int fa)
{
	if(++cnt[a[u]] == 2) feas++;
	if(feas) ans[u] = 1;
	for(int v : d[u])
		if(v != fa) 
		{
			dfs(v, u);
			if(--cnt[a[v]] == 1) feas--;
		}
}

signed main()
{
	int n; cin >> n;
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i < n; i++)
	{
		int u, v; cin >> u >> v;
		d[u].push_back(v);
		d[v].push_back(u);
	}
	dfs(1, 0);
	for(int i = 1; i <= n; i++) cout << (ans[i] ? "Yes" : "No") << endl;
	return 0;
}