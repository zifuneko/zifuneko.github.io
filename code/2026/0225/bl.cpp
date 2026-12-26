#include <bits/stdc++.h>
using namespace std;

int a[1005], dp[1005][105];
int main()
{
	// dp[i][j] 表示第 i 时刻，转移 j 次接到的最多的苹果数量
	int t, w; cin >> t >> w;
	for(int i = 1; i <= t; i++) cin >> a[i];
	for(int j = 1; j <= w + 1; j++)
		dp[1][j] = (j % 2 == a[1] % 2);
	for(int i = 2; i <= t; i++)
	{
		dp[i][1] = dp[i - 1][1] + (a[i] == 1);
		for(int j = 2; j <= w + 1; j++)
			dp[i][j] = max(dp[i - 1][j - 1] + (j % 2 == a[i] % 2),
						   dp[i - 1][j] + (j % 2 == a[i] % 2));
	}
	
	// for(int i = 1; i <= t; i++)
	// {
	// 	for(int j = 1; j <= w + 1; j++)
	// 		cout << dp[i][j] << ' ';
	// 	cout << endl;
	// }
	int ans = 0;
	for(int j = 1; j <= w + 1; j++)
		ans = max(ans, dp[t][j]);
	cout << ans;
	return 0;
}