#include<bits/stdc++.h>
using namespace std;

signed main()
{
	int T, X, last;
	cin >> T >> X >> last;
	cout << 0 << ' ' << last << endl;
	for(int i = 1; i <= T; i++) {
		int a; cin >> a;
		if(abs(last - a) >= X) {
			last = a;
			cout << i << ' ' << a << endl;
		}
	}
	return 0;
}