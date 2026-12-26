#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 505;
struct Node { int x, y; } q[MAX];
int dp[MAX][MAX], ans = 1;
signed main()
{
	// dp[i][j] 表示以第 i 个点为结尾，添加 j 个自由点的最大长度
	int n, k;
	cin >> n >> k;
	for(int i = 1; i <= n; i++)
		cin >> q[i].x >> q[i].y;

	sort(q + 1, q + n + 1, [](Node a, Node b) {
		if(a.x != b.x) return a.x < b.x;
		return a.y < b.y;
	});
	for(int i = 0; i <= n; i++)
		for(int j = 0; j <= k; j++)
			dp[i][j] = 1;

	for(int i = 1; i <= n; i++)
		for(int l = 1; l < i; l++)
			for(int j = 0; j <= k; j++) 
				if(q[l].x <= q[i].x && q[l].y <= q[i].y) {
					int d = (q[i].x - q[l].x) + (q[i].y - q[l].y);
					if(j >= (d - 1)) dp[i][j] = max(dp[i][j], dp[l][j - (d - 1)] + d);
				}
	for(int i = 1; i <= n; i++)
		for(int j = 0; j <= k; j++)
			ans = max(ans, dp[i][j] + k - j);
			// cout << dp[i][j] << " \n"[j == k];
	cout << ans;
	return 0;
}
