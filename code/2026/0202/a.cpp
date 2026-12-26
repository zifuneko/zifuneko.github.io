
#include<bits/stdc++.h>
using namespace std;

const int MAX = 2000+5;
const int MOD = 1e9+7;
int n, k, dp[MAX][105][2][2], siz[MAX];
long long tmp[105][2][2];
vector<int> edge[MAX];

void dfs(int u, int pre)
{
	dp[u][0][0][0] = dp[u][1][1][0] = 1;
	siz[u] = 1;
	for(int v : edge[u])
		if(v != pre)
		{
			dfs(v, u);
			for(int i=0; i <= min(k, siz[u]+siz[v]); i++) tmp[i][0][0] = tmp[i][1][0] = tmp[i][0][1] = tmp[i][1][1] = 0;
			for(int i=min(k, siz[u]); i>=0; i--)
				for(int j=min(k-i, siz[v]); j>=0; j--)
				{
					(tmp[i+j][0][0] += dp[u][i][0][0] * 1ll * dp[v][j][0][1]) %= MOD;
					(tmp[i+j][0][1] += dp[u][i][0][1] * 1ll * (dp[v][j][0][1] + dp[v][j][1][1])) %= MOD;
					(tmp[i+j][0][1] += dp[u][i][0][0] * 1ll * dp[v][j][1][1]) %= MOD;
					(tmp[i+j][1][0] += dp[u][i][1][0] * 1ll * (dp[v][j][0][0] + dp[v][j][0][1])) %= MOD;
					(tmp[i+j][1][1] += dp[u][i][1][0] * 1ll * (dp[v][j][1][0] + dp[v][j][1][1])) %= MOD;
					(tmp[i+j][1][1] += dp[u][i][1][1] * 1ll * (1ll * dp[v][j][0][0] + dp[v][j][0][1] + dp[v][j][1][0] + dp[v][j][1][1])) %= MOD;
				}
			for(int i=0; i<=min(k, siz[u] + siz[v]); i++)
				dp[u][i][0][0] = tmp[i][0][0],
				dp[u][i][0][1] = tmp[i][0][1],
				dp[u][i][1][0] = tmp[i][1][0],
				dp[u][i][1][1] = tmp[i][1][1];
			siz[u] += siz[v];
		} 
}

signed main()
{
	cin >> n;
	for(int i=1; i<n; i++)
	{
		int u, v; cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	dfs(1, 0);
	for(int i=0; i<=n; i++)
		cout << (dp[1][i][0][1] + dp[1][i][1][1]) % MOD << endl;
	return 0;
}