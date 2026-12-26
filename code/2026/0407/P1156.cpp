#include<bits/stdc++.h>
#define int long long
using namespace std;

// dp[i][j] 表示使用前 i 个垃圾能达到 j 高度的最大生存时间
const int MAX = 105;
struct Node {int t, f, h;} a[MAX];
bool cmp(Node a, Node b) { return a.t < b.t; }
int dp[MAX][MAX];
signed main()
{
	int D, G;
	cin >> D >> G;
	for(int i = 1; i <= G; i++)
		cin >> a[i].t >> a[i].f >> a[i].h;

	sort(a + 1, a + G + 1, cmp);
	memset(dp, -1, sizeof(dp));
	dp[0][0] = 10;
	for(int i = 1; i <= G; i++) {
		for(int j = 0; j <= 100; j++) {
			dp[i][j] = dp[i - 1][j];
			if(dp[i - 1][j] >= a[i].t) dp[i][j] = max(dp[i - 1][j] + a[i].f, dp[i][j]);
			if(j >= a[i].h && dp[i - 1][j - a[i].h] >= a[i].t) dp[i][j] = max(dp[i - 1][j - a[i].h], dp[i][j]);
		}
		if(dp[i][D] >= 0) cout << a[i].t, exit(0);
	}

	int ans = 0;
	for(int i = 1; i <= G; i++) ans = max(ans, dp[i][0]);
	cout << ans;
	return 0;
}