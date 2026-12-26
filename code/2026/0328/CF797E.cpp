#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5;
int n, k, a[MAX + 5], dp[305][MAX + 5];

void init() {
	for(int i = 1; i <= 300; i++) // k
		for(int j = n; j >= 1; j--) // p
			dp[i][j] = (i + j + a[j] > n ? 1 : dp[i][i + j + a[j]] + 1);
}

int main()
{
	cin >> n;
	for(int i = 1; i <= n; i++) cin >> a[i];
	init();
	int q; cin >> q;
	while(q--)
	{
		int p, k; cin >> p >> k;
		if(k <= 300) cout << dp[k][p] << endl;
		else
		{
			int ans = 0;
			while(p <= n) p = p + a[p] + k, ans++;
			cout << ans << endl;
		}
	}
	return 0;
}