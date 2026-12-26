#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 2e5 + 5;
int a[MAX], n, k;
signed main() {
	cin >> n >> k;
	for(int i = 1; i <= n; i++)
		cin >> a[i], a[i] %= k;
	sort(a + 1, a + n + 1);

	int ans = a[n] - a[1];
	for(int i = 2; i <= n; i++)
		ans = min(ans, a[i - 1] + k - a[i]);
	cout << ans;
	return 0;
}

