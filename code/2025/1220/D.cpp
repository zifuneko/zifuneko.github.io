#include<bits/stdc++.h>
using namespace std;

#define int long long
const int MAX = 3e5+5;
const int MOD = 998244353;
int a[MAX], b[MAX], q[MAX];

signed main()
{
	int n, m, ans = 0; cin >> n >> m;
	for(int i=1; i<=n; i++) cin >> a[i];
	for(int i=1; i<=m; i++) cin >> b[i];
	sort(b+1, b+m+1);
	for(int i=1; i<=m; i++) q[i] = q[i-1] + b[i];
	for(int i=1; i<=n; i++)
	{
		int now = upper_bound(b+1, b+m+1, a[i]) - b;
		int before = a[i] * (now-1) - q[now-1];
		int after = q[m] - q[now-1] - a[i] * (m-now+1);
		ans = ( ans + (before % MOD + after % MOD) % MOD ) % MOD;
	}
	cout << ans;
	return 0;
}