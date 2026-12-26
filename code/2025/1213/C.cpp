#include<bits/stdc++.h>
using namespace std;

struct Node{int x, y;};
vector<Node> v;
int main()
{
	int n, m, ans = 0; cin >> n >> m;
	while(m--)
	{
		int r, c; cin >> r >> c;
		int flag = 0;
		for(auto t : v) if((t.x == r || t.x+1 == r) && (t.y == c || t.y+1 == c)) {flag = 1; break;}
		if(!flag) v.push_back({r, c}), ans++;
	}
	cout << ans;
	return 0;
}
// O(m^2/2)


