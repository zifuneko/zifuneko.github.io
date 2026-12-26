
#include<bits/stdc++.h>
using namespace std;

int main()
{
	int n, m, sum = 0, ans = 1;
	cin >> n >> m;
	for(int i = 1; i <= n; i ++)
	{
		int a; cin >> a;
		if(sum + a > m) sum = a, ans ++;
		else sum += a;
	}
	cout << ans;
	return 0;
}