#include<bits/stdc++.h>
using namespace std;
#define int long long

int val[(int)1e5+5];
signed main()
{
	int n, m; cin >> n >> m; 
	for(int i=1; i<=n; i++) cin >> val[i];
	while(m--)
	{
		int p, d; string s;
		cin >> p >> d >> s;
		if(s == "Completed") val[p] = d;
	}
	for(int i=1; i<=n; i++) cout << val[i] << ' ';
	return 0;
}