#include<iostream>
#define int long long
using namespace std;

int xors(int n)
{
	if(n % 4 == 0) return n;
	if(n % 4 == 1) return 1;
	if(n % 4 == 2) return n+1;
	return 0; // if(n % 4 == 3)
}

signed main()
{
	int n, ans=0; cin >> n;
	for(int i=1; i<=n; i++)
	{
		int x, m; cin >> x >> m;
		ans ^= xors(x + m - 1) ^ xors(x - 1);
	}
	if(ans) cout << "tolik"; 
	else cout << "bolik";
	return 0;
}