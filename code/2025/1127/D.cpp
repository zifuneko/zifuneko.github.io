#include<bits/stdc++.h>
using namespace std;

int main()
{
	int mx=0, ber=0;
	for(int i=1; i<=7; i++)
	{
		int a, b; cin >> a >> b;
		if(mx < a+b) mx = a+b, ber = i;
	}
	if(mx <= 8) cout << 0;
	else cout << ber;
	return 0;
}