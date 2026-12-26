#include<bits/stdc++.h>
using namespace std;

int dp[205][10];
int main()
{
	// dp[i][j] 表示将前 i 个数，分成 j 份得到的方案
	// dp[i][j] = max(dp[i - 1][j - 1] + 1
	//                dp[i - 1][j] + j);
	int n, k; cin >> n >> k;
	for(int i = 1; i <= n; i++)
	{
		dp[i][1] = 1;
		for(int j = 2; j <= min(i, k); j++)
			dp[i][j] = max(dp[i - 1][j - 1] + 1,
			               dp[i - 1][j] + j);
	}
	cout << dp[n][k];
	return 0;
}