#include<bits/stdc++.h>
using namespace std;

int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n, m;
		cin >> n >> m;
		if(n < m * 2 + 2) cout << -1 << endl;
		else cout << n + 1 << endl;
	}
	return 0;
}