
#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
	int l, r, d, u;
	cin >> l >> r >> d >> u;

	int abl = abs(l);
	int abr = abs(r);
	int abd = abs(d);
	int abu = abs(u);
	int ans = 0;
	for(int i = 0; i <= max({abs(l), abs(r), abs(d), abs(u)}); i += 2)
	{
		if(i == 0) if(l<=0 && 0<=r && d<=0 && 0<=u) ans ++;
		else
		{
			if(abd > i) ans += min(r - l + 1, 2 * i + 1);
			if(abu > i) ans += min(r - l + 1, 2 * i + 1);
			if(abl > i) ans += min(u - d + 1, 2 * i + 1);
			if(abr > i) ans += min(u - d + 1, 2 * i + 1);
			if(abd > i && abl > i) ans--;
			if(abd > i && abr > i) ans--;
			if(abu > i && abl > i) ans--;
			if(abu > i && abr > i) ans--;
		}
	}
	cout << ans + 1;
	
	return 0;
}