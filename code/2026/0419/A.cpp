#include<bits/stdc++.h>
using namespace std;

int main()
{
	int T; cin >> T;
	while(T--)
	{
		long long n, m, k;
		cin >> n >> m >> k;
		if(k == 1 && m != 0) cout << 0 << endl;
		else if(n % k + m > k) cout << 0 << endl;
		else if(m != 0) cout << n % k << endl;
		else cout << n << endl;
	}

	return 0;
}