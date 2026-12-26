
#include<bits/stdc++.h>
using namespace std;

struct Edge { int v, w; };
vector<Edge> e[105];

// dp[u][i] 表示 u 子树保留 i 个树枝能保留的最大苹果数
int dp[105][105], n, q;
void dfs(int u, int fa)
{
	for(auto t : e[u])
		if(t.v != fa)
		{
			dfs(t.v, u);
			for(int i = q; i >= 1; i--)
				for(int j = 0; j < i; j++)
					dp[u][i] = max(dp[u][i], dp[u][i - j - 1] + dp[t.v][j] + t.w);
		}
}

int main()
{
	cin >> n >> q;
	for(int i = 1; i < n; i++)
	{
		int u, v, w;
		cin >> u >> v >> w;
		e[u].push_back({v, w});
		e[v].push_back({u, w});
	}
	dfs(1, 0);
	cout << dp[1][q];
	return 0;
}