#include<bits/stdc++.h>
#define int long long
using namespace std;

bool pd(int n)
{
	int a = n, b = 0;
	while(n)
	{
		b = b * 10 + n % 10;
		n /= 10;
	}
	if(a == b) return true;
	else return false;
}

signed main()
{
	int T; cin >> T;
	vector<int> p;
	for(int i = 1; i <= (int)1e18; i *= 2)
		p.push_back(i);
	while(T--)
	{
		int n, flag = 0; cin >> n;
		for(int i : p)
		{
			if(i > n) break;
			if(pd(n - i)) { flag = 1; break; }
		}
		if(flag) cout << "Yes" << endl;
		else cout << "No" << endl;
	}
	return 0;
}
