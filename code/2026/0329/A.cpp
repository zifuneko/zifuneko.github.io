#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
	int T;
	cin >> T;
	while(T--)
	{
		int x, y, d, k;
		cin >> x >> y >> d >> k;
		if(k <= d) cout << x << ' ' << y + k - 1 << endl;
		else if(k <= 2 * d - 2) cout << x + k - d << ' ' << y + d - k + d - 1 << endl;
		else cout << x + d - 1 << ' ' << y + k - (2 * d - 2) - 1 << endl;	
	}
	return 0;
}