#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
	int n, ans = 0, pos = 1;
	cin >> n;
	for(int i = 1; i <= n; i ++)
	{
		int l; cin >> l;
		if(pos > 0) {
			pos -= l * 2;
			if(pos < 0) ans++;
		} else {
			pos += l * 2;
			if(pos > 0) ans++;
		}
	}
	cout << ans << endl;
	return 0;
}
