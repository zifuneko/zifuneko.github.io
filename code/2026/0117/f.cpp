#include<bits/stdc++.h>
using namespace std;

int main()
{
	int x, y; cin >> x >> y;
	if(x > y) swap(x, y);
	if(x == int((sqrtl(5) + 1)*1.0 / 2 * (y - x))) cout << 0;
	else cout << 1;
	return 0;
}