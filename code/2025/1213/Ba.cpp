#include<bits/stdc++.h>
using namespace std;

set<pair<int, int>> s;
int main()
{
	int n, m, ans=0;
	cin >> n >> m;
	while(m--)
	{
		int r, c;
		cin >> r >> c;
		if( s.find({r, c}) == s.end() &&
			s.find({r+1, c}) == s.end() &&
			s.find({r, c+1}) == s.end() &&
			s.find({r+1, c+1}) == s.end() )
		{
			s.insert({r, c});
			s.insert({r+1, c});
			s.insert({r, c+1});
			s.insert({r+1, c+1});
			ans ++;
		}
	}
	cout << ans;
	
	return 0;
}

