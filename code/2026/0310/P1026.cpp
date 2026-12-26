#include<bits/stdc++.h>
using namespace std;

typedef unsigned long long ULL;
const int base = 131;
ULL v[10];
ULL value(string s)
{
	ULL ans = 0;
	for(auto t : s) ans = ans * base + t;
	return ans;
}
#define int long long

const int MAX = 205;
int w[MAX][MAX], dp[MAX][50], vis[MAX], siz[20];
signed main()
{
	int p, k; string s = " ";
	cin >> p >> k;
	for(int i = 1; i <= p; i++) { string a; cin >> a; s += a; }
	int q; cin >> q;
	for(int i = 1; i <= q; i++) { string a; cin >> a; siz[i] = a.size(), v[i] = value(a); }

	// 预处理每个区间的贡献
	int n = s.size() - 1;
	for(int i = 1; i <= n; i++)
	{
		memset(vis, 0, sizeof(vis));
		for(int j = i; j <= n; j++)
		{
			w[i][j] = w[i][j - 1];
			for(int r = 1; r <= q; r++)
			{
				int l = j - siz[r] + 1;
				if(l < i || vis[l]) continue;
				string t; for(int d = l; d <= j; d++) t += s[d];
				if(value(t) == v[r]) w[i][j]++, vis[l] = 1;
			}
		}
	}

	// dp[i][j] 表示前 i 个字符，划分了 j 段的最大个数
	
	memset(dp, 0xcf, sizeof(dp));
	dp[0][0] = 0;
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= min(i, k); j++)
			for(int f = 1; f <= i; f++)
				dp[i][j] = max(dp[i][j], dp[f - 1][j - 1] + w[f][i]);

	cout << dp[n][k];
	return 0;
}