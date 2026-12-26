
#include<bits/stdc++.h>
#define int long long
using namespace std;

int calc(int l1, int r1, int l2, int r2) { return max(0LL, min(r1, r2) - max(l1, l2) + 1); }
signed main()
{
	int l, r, d, u;
	cin >> l >> r >> d >> u;

	int ans = 0;
	for(int i = 0; i <= max({abs(l), abs(r), abs(d), abs(u)}); i += 2)
	{
		if(i == 0) { if(l <= 0 && 0 <= r && d <= 0 && 0 <= u) ans ++; }
		else
		{
	        ans += calc(l, r, -i, i) * (d <= i && i <= u); // y=i
	        ans += calc(l, r, -i, i) * (d <= -i && -i <= u); // y=-i
	        ans += calc(d, u, -i, i) * (l <= i && i <= r); // x=i
	        ans += calc(d, u, -i, i) * (l <= -i && -i <= r); // x=-i

	        if(l <= i && i <= r && d <= i && i <= u) ans--;
	        if(l <= i && i <= r && d <= -i && -i <= u) ans--;
	        if(l <= -i && -i <= r && d <= i && i <= u) ans--;
	        if(l <= -i && -i <= r && d <= -i && -i <= u) ans--;
		}
	}
	cout << ans;
	
	return 0;
}