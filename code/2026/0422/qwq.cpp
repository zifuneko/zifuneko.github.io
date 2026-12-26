#include<bits/stdc++.h>
#define int __int128
using namespace std;

void print(int x) {
    if(x > 9) print(x / 10);
    putchar(x % 10 + '0');
}

signed main()
{
	signed n, k;
	cin >> n >> k;
	string s; cin >> s;
	int dp[50][15] = {0};
	// dp[i][j] 表示僅使用前 i 個數，分成 j 個部分得到的最大乘積
	int x = 0;
	for(signed i = 0; i < n; i++) 
		x = x * 10 + s[i] - '0',
		dp[i][0] = x;

	for(signed i = 0; i < n; i++) 
		for(signed j = 1; j <= k; j++)
		{
			if(j >= i + 1) continue;
			for(signed l = i; l >= j; l--)
			{
				int num = 0;
				for(signed d = l; d <= i; d++) num = num * 10 + s[d] - '0';
				dp[i][j] = max(dp[i][j], dp[l - 1][j - 1] * num);
			}
		}

	print(dp[n - 1][k]);

	return 0;
}