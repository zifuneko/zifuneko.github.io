#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
	int n, m;
	cin >> n >> m;
	for(int k=0; k<=60; k++)
	{
		int s = 1ll << k;
		if(s > m) break;
		if(s > n - 1 && s + n - 1 <= m)
		{ for(int i=0; i<n; i++) cout << s + i << ' '; exit(0); }
	}
	return 0;
}