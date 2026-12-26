#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int n, a[505], q[505]; 
	cin >> n;
	for(int i=1; i<=n; i++)
		cin >> a[i], q[i] = q[i-1] + a[i];
}

int main()
{
	int t; cin >> t;
	while(t--) solve();

	return 0;
}