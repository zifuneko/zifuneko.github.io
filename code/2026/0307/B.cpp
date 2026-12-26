#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e3 + 5;
int c[MAX];
signed main()
{
	int n, m, ans = 0; 
	cin >> n >> m;
	for(int i = 1; i <= m; i++) cin >> c[i];
	for(int i = 1; i <= n; i++)
	{
		int a, b; cin >> a >> b;
		ans += min(c[a], b);
		c[a] = max(c[a] - b, 0);
	}
	cout << ans;
	return 0;
}