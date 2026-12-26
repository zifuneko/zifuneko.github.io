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
	for(int i = 1; i <= n; i++)
	{
		char s; cin >> s;
		if(s == 'A') a[i] = 1;
		else if(s == 'C') a[i] = 2;
		else if(s == 'G') a[i] = 3;
		else if(s == 'T') a[i] = 4;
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
	// memset(dp, 0xcf, sizeof(dp));
	// dp[i][j] 表示使用 a 串前 i 个字符，b 串前 j 个字符所获得的最大的相似度。
	dp[0][0] = 0;
	for(int i = 1; i <= n; i++) 
		dp[i][0] = dp[i - 1][0] + d[a[i]][5],
		dp[0][i] = dp[0][i - 1] + d[b[i]][5];
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= m; j++)
			dp[i][j] = max({dp[i - 1][j] + d[a[i]][5],
							dp[i][j - 1] + d[b[j]][5],
							dp[i - 1][j - 1] + d[a[i]][b[j]]});
	cout << dp[n][m];

	return 0;
}