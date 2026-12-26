#include<bits/stdc++.h>
using namespace std;

signed main()
{
	int n, x; cin >> n >> x;
	for(int i = 1; i <= n; i ++)
	{
		int a; cin >> a;
		if(a < x) cout << 1 << endl, x = a;
		else cout << 0 << endl;
	}
	return 0;
}