#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e6+5;
int a[MAX], dp[MAX];
signed main()
{
	int n; cin >> n;
	for(int i = 1; i <= n; i++) cin >> a[i];
	// dp[i] 表示前 i 个人所能组成的最多的小队
	for(int i = 1; i <= n; i++)
	{
		unordered_map<int, int> cnt;
		int mx = 0, l = i;
		for(l; l >= 1; l--)
		{
			mx = max(mx, ++cnt[a[l]]);
			if(i - l + 1 > 1 && mx > (i - l + 1) / 2) break;
		}
		if(l == 0) dp[i] = dp[i - 1];
		else dp[i] = max(dp[i - 1], dp[l - 1] + 1);
	}
	cout << dp[n];

	return 0;
}