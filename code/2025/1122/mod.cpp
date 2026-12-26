#include<bits/stdc++.h>
using namespace std;

int a[(int)1e5+5];
void solve()
{
	int n, mx=0;
	cin >> n;
	for(int i=1; i<=n; i++) cin >> a[i], mx = max(mx, a[i]);
	int ans = 0;
	for(int i=1; i<=mx+1; i++)
	{
		int mx=0, mn=0x3f3f3f3f;
		for(int j=1; j<=n; j++)
			mx = max(mx, a[j] % i),
			mn = min(mn, a[j] % i);
		ans = max(ans, mx - mn);
	}
	cout << ans << endl;
}

int main()
{
	// int s = clock();

	// freopen("mod3.in", "r", stdin);
	// freopen("mod.out", "w", stdout);
	int T; cin >>T;
	while(T--) solve();
	// cerr << clock() - s;
	return 0;
}