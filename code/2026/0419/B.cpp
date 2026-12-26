#include<bits/stdc++.h>
using namespace std;

int main()
{
	int T; cin >> T;
	while(T--)
	{
		long long n, m, k;
		cin >> n >> m >> k;
		while(k-- && n) 
			n = n & max(n - m, 0ll);
		cout << n << endl;
	}

	return 0;
}