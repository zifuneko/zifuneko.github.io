#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
int a[MAX], b[MAX], c[MAX], dp[MAX][5][5];
int main()
{
	int n; cin >> n;
	for(int i=1; i<=n; i++)
		cin >> a[i] >> b[i] >> c[i];
	// dp[i][j][k] 表示种前 i 棵树的第 j 棵树，高度为 10j，比两边都高(k=1)或低(k=0)的最大价值。[]
	a[n+1] = a[1], b[n+1] = b[1], c[n+1] = c[1];
	for(int i=2; i<=n+1; i++)
	{	
		dp[i][1][0] = max(dp[i-1][2][1], dp[i-1][3][1]) + a[i];
		dp[i][2][0] = dp[i-1][3][1] + b[i];
		dp[i][2][1] = dp[i-1][1][0] + b[i];
		dp[i][3][1] = max(dp[i-1][1][0], dp[i-1][2][0]) + c[i];
	}
	cout << max({dp[n+1][1][0], dp[n+1][2][0], dp[n+1][2][1], dp[n+1][3][1]}) << endl;

	return 0;
}