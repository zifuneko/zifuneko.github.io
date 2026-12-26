
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e3+5;
class dsu {
public:
	int fa[MAX], siz[MAX], W;
	dsu(int n) {
		W = n;
		for(int i = 0; i <= n; i++) fa[i] = i, siz[i] = 1;
	}
	void init(int n) { W = n; for(int i = 0; i <= n; i++) fa[i] = i, siz[i] = 1; }
	int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
	int merge(int x, int y) 
	{
		if(find(x) == find(y)) return siz[find(x)];
		if(siz[find(x)] > siz[find(y)])
			siz[find(x)] += siz[find(y)],
			fa[find(y)] = fa[find(x)];
		else 
			siz[find(y)] += siz[find(x)],
			fa[find(x)] = fa[find(y)];
		return max(siz[find(x)], siz[find(y)]);
	}
} dsu(0);

const int M = 1e5+5;
struct Edge { int x, y, t; } r[M];
bool comp(Edge a, Edge b) { return a.t < b.t; }

int main()
{
	int n, m; cin >> n >> m;
	dsu.init(n);
	for(int i = 1; i <= m; i++)
		cin >> r[i].x >> r[i].y >> r[i].t;
	sort(r + 1, r + m + 1, comp);
	for(int i = 1; i <= m; i++)
		if(dsu.merge(r[i].x, r[i].y) == n)
			cout << r[i].t, exit(0);
	cout << -1;
	return 0;
}