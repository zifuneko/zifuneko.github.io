
#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1005;
int a[MAX], b[MAX];

bool ish(int n)
{
	int x = n, y = 0;
	while(n) y <<= 1, y += (n & 1), n >>= 1;
	if(x == y) return true;
	return false;
}

signed main()
{
	int n; cin >> n;
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= n; i++) cin >> b[i];
	int ans = 0;
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= n; j++)
			if(ish(__gcd(a[i], b[j])))
				ans ++;
	cout << ans;
	return 0;
}