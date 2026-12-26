#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5 + 5;
int a[MAX], c[MAX];
signed main()
{
	int n; cin >> n;
	for(int i = 1; i <= n; i++)
		cin >> a[i], c[i] = a[i] + a[i - 1]; 
	int m; cin >> m;
	while(m --)
	{
		int l, r;
		cin >> l >> r;
		cout << q[r] - q[l - 1] << endl;
	}
	return 0;
}