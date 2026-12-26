#include<bits/stdc++.h>
#define int long long
using namespace std;

const int M = 21;
int n, dp[(1ll << M)], dis[M][M];
signed main()
{
	cin >> n;
	for(int i = 1; i <= n; i++)
		for(int j = i + 1; j <= n; j++)
			cin >> dis[i][j], dis[j][i] = dis[i][j];
	for(int i = 0; i <= (1ll << n); i++)
		for(int a = 1, wa = 1; a <= n; a++, wa <<= 1)
			for(int b = 1, wb = 1; b <= n; b++, wb <<= 1)
				if(a != b && (wa & i) == 0 && (wb & i) == 0)
					dp[i + wa + wb] = max(dp[i + wa + wb], dp[i] + dis[a][b]);
	cout << *max_element(dp, dp + (1ll << n));
	return 0;
}
