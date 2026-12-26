#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
int p[MAX], h[MAX];
vector<int> e[MAX];

int hp = 0, uhp = 0, flag = 0;
void dfs(int u, int fa)
{
	cout << u << ' ' << hp << ' ' << uhp << ' ' << flag << endl;
	// if(flag) return;
	for(auto v : e[u])
		if(v != fa)
			dfs(v, u);
	// if(flag) return;
	uhp += p[u];
	if(uhp - hp >= h[u])
	{
		if(abs(uhp - hp - h[u]) % 2 == 0) {
			int ms = (uhp - hp - h[u]) / 2;
			hp += ms;
			uhp -= ms;
		} else {
			flag = 1;
		}
	} else {
		flag = 1;
	}
	
}

int main()
{
	int t; cin >> t;
	while(t--)
	{
		int n, m;
		cin >> n >> m;
		for(int i = 1; i <= n; i++) cin >> p[i];
		for(int i = 1; i <= n; i++) cin >> h[i];
		for(int i = 1; i < n; i++)
		{
			int x, y; cin >> x >> y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		dfs(1, 0);
		if(flag) cout << "NO" << endl;
		else cout << "YES" << endl;
		for(int i = 1; i <= n; i++)
			p[i] = h[i] = 0, e[i].clear();
		flag = hp = uhp = 0;
	}
	return 0;
}