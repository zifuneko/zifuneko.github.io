#include<bits/stdc++.h>
using namespace std;

int main()
{
	int n, ans = 0; string s; cin >> n >> s;
	
	map<char, int> mp;
	for(int i=0; i<s.size(); i++) mp[s[i]] ++;
	for(auto it=mp.begin(); it!=mp.end(); ++it)
		if(it->second > 1) ans += it->second;
	cout << ans - 1;
	return 0;
}