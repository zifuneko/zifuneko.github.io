#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 5e3+5;
const int MOD = 998244353;
int n, m, root = 1;
int c[MAX], d[MAX], dp[MAX][MAX][2], siz[MAX];
vector<int> edge[MAX];

// dp[u][i][0/1] 表示 u 子树下有 i 个联通块，u 选了/没选的情况数。
void dfs(int u, int pre)
{
	dp[u][0][0] = dp[u][1][1] = 1;
	siz[u] = 1;
	for(int v : edge[u])
		if(v != pre)
		{
			dfs(v, u); // 得到 v 的背包
			for(int i=siz[u]; i>=0; i--) // 枚举 u 联通块的背包重量
				for(int j=siz[v]; j>=1; j--) // 枚举 v 联通块的背包重量
				{
					(dp[u][i+j][0] += dp[u][i][0] * dp[v][j][0]) %= MOD;
					(dp[u][i+j][0] += dp[u][i][0] * dp[v][j][1]) %= MOD;
					(dp[u][i+j][1] += dp[u][i][1] * dp[v][j][0]) %= MOD;
					(dp[u][i+j - 1][1] += dp[u][i][1] * dp[v][j][1]) %= MOD;
				}
			siz[u] += siz[v];
		}
}

signed main()
{
    cin >> n;
    for(int i=1; i<n; i++)
    {
        int a, b; cin >> a >> b;
        edge[a].push_back(b);
        edge[b].push_back(a);
    }
    dfs(root, 0);
	for(int i=1; i<=n; i++)
		cout << (dp[root][i][0] + dp[root][i][1]) % MOD << endl;
    return 0;
}