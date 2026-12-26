#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 5005; 
int a[MAX], dp[MAX], f[MAX];
signed main()
{
	int n; cin >> n;
	for(int i = 1; i <= n; i++) cin >> a[i];

	for(int i = 1; i <= n; i++)
	{
		dp[i] = 1, f[i] = 1;
		for(int j = i - 1; j >= 1; j--) 
		{
			if(a[i] < a[j]) 
			{
				if(dp[i] < dp[j] + 1) 
					dp[i] = dp[j] + 1, f[i] = f[j];
				else if(dp[i] == dp[j] + 1) 
					f[i] += f[j];
			}
			// cout << i << ' ' << j << ' ' << dp[i] << ' ' << dp[j] << ' ' << f[i] << ' ' << f[j] << endl;
		}
		// 如果 a 相同，且 dp 值相同，那么这两个就是相同的，直接把前面删除即可去重。
		for(int j = 1; j <= i - 1; j++)
			if(a[i] == a[j] && dp[i] == dp[j]) f[j] = 0;
	}

	int ans = 0, plan = 0;
	// for(int i = 1; i <= n; i++) cout << a[i] << ' ' << dp[i] << ' ' << f[i] << endl;
	for(int i = 1; i <= n; i++) ans = max(ans, dp[i]);
	for(int i = 1; i <= n; i++) if(dp[i] == ans) plan += f[i];
	cout << ans << ' ' << plan;
	return 0;
}