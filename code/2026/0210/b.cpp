#include<bits/stdc++.h>
#define int long long
using namespace std;

// 0, 0 -> !0
// 0, !0 -> !0
// !0, !0 -> 0

int mex(int x, int y)
{
	if(x > y) swap(x, y);
	if(x == 0 && y == 0) return 1;
	if(x == 0)
	{
		if(y == 1) return 2;
		else return 1;
	}

	return 0;
}

void solve()
{
	int n; cin >> n;
	vector<int> a;
	for(int i = 1; i <= n; i++)
	{
		int x; cin >> x;
		a.push_back(x);
	}
	if(n == 2 && (a[0] == 0 || a[1] == 0)) { cout << -1 << endl; return; }
	sort(a.begin(), a.end());
	int t0 = 0, i = 0;
	for(i = 0; i < n; i++) 
		if(t == 0) 
		else break;
	int pre = a[i];
	for(i = i + 1; i < n; i++)
		cout << pre << a[i],
		pre = mex(pre, a[i]);
}

signed main()
{
	int T; cin >> T;
	while(T--) solve();
	
	return 0;
}