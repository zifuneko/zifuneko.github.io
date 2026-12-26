#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve()
{
	int n; cin >> n;
	vector<int> a(n+1);
	int sum = 0;
	for(int i=1; i<=n; i++) cin >> a[i], sum += a[i];
	int q[n+10] = {0};
	for(int i=1; i<=n; i++)
		q[i] = q[i-1] + a[i];
	for(int i=1; i<n; i++)
		if(q[i] > sum - q[i]) cout << 1;
		else
		{
			if(a[i] > a[i+1] && (q[i] + a[i+1]) > (sum - q[i] - a[i+1])) cout << 1;
			else cout << 0;
		}

	cout << endl;
}

signed main()
{
	// freopen("war3.in", "r", stdin);
	// freopen("war3.out", "w", stdout);
	int T; cin >> T;
	while(T--) solve();
	return 0;
}