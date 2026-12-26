#include<bits/stdc++.h>
using namespace std;

int d[6][6] =
{
	{0, 0, 0, 0, 0, 0},
	{0, 5, -1, -2, -1, -3},
	{0, -1, 5, -3, -2, -4},
	{0, -2, -3, 5, -2, -2},
	{0, -1, -2, -2, 5, -1},
	{0, -3, -4, -2, -1, 0}
};

int a[205], b[205], dp[205][205];
int main()
{
	int n, m;
	cin >> n;
	for(int i = 1; i <= n * 2; i++)
	{
		char s; cin >> s;
		if(s == 'A') a[i] = 1;
		else if(s == 'C') a[i] = 2;
		else if(s == 'G') a[i] = 3;
		else if(s == 'T') a[i] = 4;
		a[++i] = 0;
	}
	
	cin >> m;
	for(int i = 1; i <= m; i++)
	{
		char s; cin >> s;
		if(s == 'A') b[i] = 1;
		else if(s == 'C') b[i] = 2;
		else if(s == 'G') b[i] = 3;
		else if(s == 'T') b[i] = 4;
	}

	// dp[i][j] 表示前 i 个字符，使用 j 个 - 所获得的最大的相似度。
	// if(n < m)
	// 	swap(n, m),
	// 	swap(a, b);

	memset(dp, 0xcf, sizeof(dp));
	dp[0][0] = 0;
	for(int i = 1; i <= 2 * n; i++)
	{
		dp[i][0] = dp[i - 1][0] + d[a[i]][b[i]];
		for(int j = max(1, i - m); j <= i; j++)
			dp[i][j] = max(dp[i - 1][j - 1] + d[a[i]][5],
						dp[i - 1][j] + d[a[i]][b[i - j]]);
	}
	int ans = 0;
	for(int i = 0; i <= 2 * n; i++) ans = max(ans, dp[2 * n][i]);
	cout << ans;
	
	// for(int i = 0; i <= 2 * n; i++)
	// {
	// 	for(int j = 0; j <= 2 * n; j++)
	// 		if(dp[i][j] == 0xcfcfcfcf) cout << -1 << ' ';
	// 		else cout << dp[i][j] << ' ';
	// 	cout << endl;
	// }

	return 0;
}