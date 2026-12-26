#include<bits/stdc++.h>
using namespace std;

const int MAX = 5e3+5;
int n, m, root = 1;
int c[MAX], d[MAX], dp[MAX][MAX][2], siz[MAX];
vector<int> edge[MAX];

void dfs(int u)
{
	dp[u][0][0] = 0;
	dp[u][1][0] = c[u];
	dp[u][1][1] = c[u] - d[u];
	siz[u] = 1;
	for(int v : edge[u])
	{
		dfs(v); // 得到 v 的背包
		for(int i=siz[u]; i>=0; i--) // 枚举 u 联通块的背包重量
			for(int j=siz[v]; j>=0; j--) // 枚举 v 联通块的背包重量
			{
				dp[u][i+j][0] = min(dp[u][i+j][0], dp[u][i][0] + dp[v][j][0]);
				dp[u][i+j][1] = min(dp[u][i+j][1], dp[u][i][1] + dp[v][j][0]);
				dp[u][i+j][1] = min(dp[u][i+j][1], dp[u][i][1] + dp[v][j][1]);
			}
		siz[u] += siz[v];
	}
}

int main()
{
	memset(dp, 0x3f, sizeof(dp));
    cin >> n >> m;
    for(int i=1; i<=n; i++)
    {
        cin >> c[i] >> d[i];
        if(i >= 2) { int x; cin >> x; edge[x].push_back(i); }
    }
    dfs(1);
    int ans = 0; 
	for(int i=0; i<=n; i++)
		if(dp[1][i][0] <= m || dp[1][i][1] <= m) ans = i;
    cout << ans << endl;
    return 0;
}