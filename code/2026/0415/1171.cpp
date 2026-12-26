#include<bits/stdc++.h>
#define int long long
using namespace std;

const int M = 21;
// dp[i][j] 表示走过状态为 i 的最终在 j 的最短路
int n, dp[(1ll << M)][M], dis[M][M];
signed main()
{
	cin >> n;
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= n; j++)
			cin >> dis[i][j];
	memset(dp, 0x3f, sizeof(dp));
	dp[1][1] = 0;
	for(int i = 1; i < (1ll << n); i++)
		for(int a = 1, wa = 1; a <= n; a++, wa <<= 1)
			for(int j = 1; j <= n; j++)
				if(a != j && (wa & i) == 0)
					dp[i | wa][a] = min(dp[i | wa][a], dp[i][j] + dis[j][a]);
	int ans = INT_MAX;
	for(int j = 1; j <= n; j++)
		ans = min(ans, dp[(1 << n) - 1][j] + dis[j][1]);
	cout << ans << endl;
	return 0;
}
