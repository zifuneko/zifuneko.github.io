#include<bits/stdc++.h>
using namespace std;

struct Node{int x, y;};
map<pair<int, int>> mp;
int main()
{
	int n, m, ans = 0; cin >> n >> m;
	while(m--)
	{
		int r, c; cin >> r >> c;
		if( mp[{r, c}] == 0 &&
			mp[make_pair(r+1, c)]++ == 0 &&
			mp[pair<int, int>(r, c+1)]++ == 0 &&
			mp[pair<int, int>(r+1, c+1)]++ == 0)
			ans ++;
	}
	cout << ans;
	return 0;
}
// O(m^2/2)


