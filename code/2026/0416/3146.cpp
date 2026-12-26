#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 2e3 + 5;
int v[MAX], n, dp[MAX][MAX], ans = 0;
signed main()
{
	cin >> n;
	for(int i = 1; i <= n; i++) 
		cin >> dp[i][i], ans = max(ans, dp[i][i]);

	// dp[i][j] 合并 [i, j] 的数字的最大分数
	for(int len = 2; len <= n; len++)
		for(int i = 1; i <= n - len + 1; i++)
		{
			int j = i + len - 1;
			for(int k = i; k < j; k++)
				if(dp[i][k] == dp[k + 1][j] && dp[i][k])
					dp[i][j] = max(dp[i][j], dp[i][k] + 1);
			ans = max(ans, dp[i][j]);
		}

	cout << ans;

	return 0;
}
