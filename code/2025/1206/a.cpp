#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
	int t; cin >> t;
	while(t--)
	{
		int n; set<int> s; cin >> n;
		for(int i=1; i<=n; i++) {int a; cin >> a; s.insert(a);}
		cout << *s.lower_bound(s.size()) << endl;
	}
	return 0;
}