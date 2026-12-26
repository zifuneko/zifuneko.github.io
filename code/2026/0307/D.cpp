#include<bits/stdc++.h>
// #define int long long
using namespace std;

signed main()
{
	int y; cin >> y;
	int y1 = y, x = 0; 
	while(y1) 
	{
		x += y1 % 10, 
		y1 /= 10;	
	}
	if(int(sqrt(y)) * int(sqrt(y)) == y && int(sqrt(x)) * int(sqrt(x)) == x) cout << "Yes";
	else cout << "No";
	return 0;
}