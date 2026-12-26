
#include<bits/stdc++.h>
#define int long long
using namespace std;

int a[(int)1e5+5];
signed main()
{
	int n, k; cin >> n >> k;
	for(int i = 1; i <= n; i++) cin >> a[i];
	sort(a + 1, a + n + 1);

	int ans = 0;
	for(int l = 1; l < n; l++)
		for(int r = l + 1; r <= n; r++)
			for(int i = l; i < r; i++)
				for(int j = i + 1; j <= r; j++)
					ans += ((j - 1) * k + a[j]) - ((i - 1) * k + a[i]);
	cout << ans;
	return 0;
}
