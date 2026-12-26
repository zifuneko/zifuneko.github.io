#include<bits/stdc++.h>
using namespace std;
const int MAX = 105;
const int MOD = 1e9;

int f[MAX][MAX], e[MAX][MAX], ans = 0;
signed main()
{
	int n, m; cin >> n >> m;
	memset(e, 0x3f, sizeof(e));
	for(int i = 1; i <= m; i++)
	{
		int u, v, w;
		cin >> u >> v >> w;
		e[u][v] = min(e[u][v], w);
	}

	for(int l = 1; l <= n; l++)
	{
		for(int r = l; r <= n; r++)
		{
			memset(f, 0x3f, sizeof(f));
			for(int i = l; i <= r; i++)
				for(int j = 1; j <= n; j++)
					f[i][j] = e[i][j];
			// for(auto t : e[r])
			// {
			// 	f[t.u][t.v] = min(f[t.u][t.v], t.w);
			// 	for(int i = l; i <= r; i++)
			// 		for(int j = l; j <= r; j++)
			// 			f[i][j] = f[]
			// }
			for(int i = l; i <= r; i++)
				for(int j = l; j <= r; j++)
					for(int k = i; k <= j; i++)
						f[i][j] = min(f[i][k] + f[k][j], f[i][j]);
			for(int i = l; i <= r; i++)
				for(int j = l; j <= r; j++)
					ans = (ans + f[i][j]) % MOD;
		}
	}
	cout << ans << endl;
	return 0;
}