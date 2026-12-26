#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main()
{
	int t; cin >> t;
	while(t--)
	{
		int n, k, ans=0x3f3f3f3f;
		cin >> n >> k;
		for(int i=0; i<=n; i++)
			for(int j=0; j<=n; j++)
				if(i * j > n) break;
				else ans = min(ans, i + j + k * (n - i * j));
		cout << ans << endl;
	}

	return 0;
}