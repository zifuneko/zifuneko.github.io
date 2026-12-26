#include<bits/stdc++.h>
#define int long long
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
		e[v][u] = min(e[v][u], w);
	}

	for(int l = 1; l <= n; l++)
	{
		for(int r = l; r <= n; r++)
		{
			for(int i = l; i <= r; i++)
				for(int j = l; j <= r; j++)
					f[i][j] = e[i][j];
			for(int i = 1; i <= n; i++) f[i][i] = 0;

			for(int k = l; k <= r; k++)
				for(int i = l; i <= r; i++)
					for(int j = l; j <= r; j++)
						f[i][j] = min(f[i][k] + f[k][j], f[i][j]);

			for(int i = l; i <= r; i++)
				for(int j = i; j <= r; j++)
					if(f[i][j] < 0x3f3f3f3f3f3f3f3f)
						ans = (ans + f[i][j]) % MOD;
		}
	}
	cout << ans << endl;
	return 0;
}