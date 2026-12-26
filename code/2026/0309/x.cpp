#include<bits/stdc++.h>
using namespace std;

int dp[205][10];
int main()
{
	int n, k; cin >> n >> k;
	dp[0][0] = 1;
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= min(i, k); j++)
			dp[i][j] = dp[i-1][j-1] + dp[i-j][j];
	cout << dp[n][k];
	return 0;
}