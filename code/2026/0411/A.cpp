#include<iostream>
using namespace std;

signed main()
{
	int flag = 0, n;
	string s; cin >> n >> s;
	for(auto t : s)
		if(flag) cout << t;
		else if(t != 'o') flag = 1, cout << t;
	return 0;

}