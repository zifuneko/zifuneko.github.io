
#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
	int n, s, x, ans = 0;
	cin >> n >> s >> x;
	for(int i = 1; i <= n; i++)
	{
		int a; cin >> a;
		if(a == -1) continue;
		if(a == 0) ans += x;
		else ans += x - a;
		if(ans >= s) cout << i, exit(0);
	}
	cout << -1;
	return 0;
}