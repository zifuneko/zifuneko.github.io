#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 2e3 + 5;
int v[MAX], n, dp[MAX][MAX];
signed main()
{
	cin >> n;
	for(int i = 1; i <= n; i++) cin >> v[i], dp[i][i] = v[i] * n;

	// dp[i][j] 表示卖在 [i, j] 之间零食得到钱数的最大值
	for(int len = 2; len <= n; len++)
		for(int i = 1; i <= n - len + 1; i++)
		{
			int j = i + len - 1;
			dp[i][j] = max(dp[i + 1][j] + v[i] * (n - len + 1), dp[i][j - 1] + v[j] * (n - len + 1));
		}
	// for(int len = 1; len <= n; len++)
	// {
	// 	for(int i = 1; i <= n - len + 1; i++)
	// 		cout << dp[i][i + len - 1] << " ";
	// 	cout << endl;
	// }
	cout << dp[1][n];

	return 0;
}
