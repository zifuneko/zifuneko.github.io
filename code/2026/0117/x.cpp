#include<bits/stdc++.h>
using namespace std;

int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n; cin >> n;
		vector<int> a(n);
		for(int i=0; i<n; i++) cin >> a[i];
		int xr = 0; for(int t : a) xr ^= t;
		if(xr == 0) cout << "No" << endl;
		else cout << "Yes" << endl;
	}
	return 0;
}