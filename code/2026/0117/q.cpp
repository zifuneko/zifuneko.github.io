#include<iostream>
#define int long long
using namespace std;

int SG(int x, int k)
{
	if(k % 2 == 0)
	{
		if(x == 0) return 0;
		if(x == 1) return 1;
		if(x == 2) return 2;
		if(x % 2 == 1) return 0;
		return 1;
	}
	else
	{
		if(x == 0) return 0;
		if(x == 1) return 1;
		if(x == 2) return 0;
		if(x == 3) return 1;
		if(x % 2 == 1) return 0;
		int cnt = 0; while (x % 2 == 0) { x /= 2; cnt++; }
		if (x == 3) { return (cnt % 2 == 0) ? 1 : 2; }
        if (x == 1) { return (cnt % 2 == 1) ? 1 : 2; }
        return (cnt % 2 == 0) ? 2 : 1;
	}
}

signed main()
{
	int n, k, ans=0; cin >> n >> k;
	for(int i=1; i<=n; i++)
	{
		int a; cin >> a;
		ans ^= SG(a, k);
	}
	if(ans) cout << "Kevin"; 
	else cout << "Nicky";
	return 0;
}