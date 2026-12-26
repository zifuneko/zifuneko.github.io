#include<bits/stdc++.h>
using namespace std;

map<int, int> mp;
const int MAX = 3e5 + 5;
vector<int> e[MAX];
int vis[MAX], ans = 0;

void dfs(int u)
{
	for(auto v : e[u])
		if(vis[v] == 0)
		 	vis[v] = 1, ans++, dfs(v);
}

int main()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i++)
	{
		int a, b;
		cin >> a >> b;
		e[a].push_back(b);
	}
	vis[1] = 1, ans++;
	dfs(1);
	cout << ans;

	return 0;
}