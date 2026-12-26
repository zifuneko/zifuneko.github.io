#include<bits/stdc++.h>
using namespace std;

signed main()
{
	string s; cin >> s;
	int t[20] = {0};
	for(int i=0; i<s.size(); i++) t[s[i]-'0']+=1;
	// for(int i=0; i<=9; i++) cout << t[i] << ' ';
	for(int i=1; i<=9; i++) {if(t[i]) cout << i, t[i]--; break;}
	for(int i=0; i<=9; i++)
		for(int j=1; j<=t[i]; j++)
			cout << i;
	return 0;
}