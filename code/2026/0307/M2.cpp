#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e6+5;
unordered_map<int, int> mp;
int fa[MAX], t[MAX];
int find(int x) { return fa[x] == x ? x : fa[x] = find(x); }
void merge(int x, int y) { fa[find(x)] = fa[find(y)]; }
void init(int n) { for(int i = 0; i <= n; i++) fa[i] = i; }

signed main()
{
	int n, m, ans = 0; cin >> n >> m;
	init(n);
	for(int i = 1; i <= m; i++)
	{
		int u, v; cin >> u >> v;
		if((mp.find(u) != mp.end() && mp[u] == v) || (mp.find(v) != mp.end() && mp[v] == u)) ans++;
		else mp[u] = v, merge(u, v);
		cout << i << endl;
	}
	for(int i = 1; i <= n; i++) t[find(i)]++;
	for(int i = 1; i <= n; i++) cout << t[i] << ' ';
	for(int i = 1; i <= n; i++)
		if(t[i]) ans ++;
	cout << ans << endl;
	return 0;
}