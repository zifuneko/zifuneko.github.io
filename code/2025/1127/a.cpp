#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
	const int MOD = 1e9+7;
	int n; cin >> n;
	vector<int> a(n+1), b(n+1);
	for(int i=1; i<=n; i++) cin >> a[i];
	for(int i=1; i<=n; i++) cin >> b[i];
	vector<int> p(n+1), q(n+1);
	for(int i=1; i<=n; i++) p[i] = (p[i-1] + a[i]) % MOD;
	for(int i=1; i<=n; i++) q[i] = (q[i-1] + b[i]) % MOD;
	vector<int> p2(n+2), q2(n+2), pq(n+2);
	for(int i=n; i>=1; i--)
	{
		p2[i] = (p2[i+1] + p[i]) % MOD;
		q2[i] = (q2[i+1] + q[i]) % MOD;
		pq[i] = (pq[i+1] + p[i] * q[i]) % MOD;
	}
	int ans = 0;
	for(int l=0; l<n; l++)
		ans = ((ans + pq[l+1] - q[l] * p2[l+1] - p[l] * q2[l+1] + (n-l) * p[l] % MOD * q[l]) % MOD + MOD) % MOD;
	cout << ans;
	return 0;
}