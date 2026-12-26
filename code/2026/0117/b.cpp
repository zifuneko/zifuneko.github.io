#include<bits/stdc++.h>
using namespace std;

double phi = 1.618033988749895;
signed main()
{
	long long a, b; cin >> a >> b;
	if(a > b) swap(a, b);
	long long c = b - a;
	if(a == int(phi * c)) cout << 0;
	else cout << 1;
	return 0;
}