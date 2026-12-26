
#include<bits/stdc++.h>
using namespace std;
const int MAX = 1e5 + 5;

int r[MAX];
int f[1005][MAX], fo[MAX], siz = 0, to[MAX], ans = 0;

struct Edge{ int id, res; };
bool vis[MAX];
void bfs(int x, int fx) 
{
	queue<Edge> q;
	q.push({fx, 0});
	while(!q.empty())
	{
		Edge t = q.front(); 
		q.pop();
		f[x][t.id] = t.res;
		if(r[t.id] && vis[r[t.id]] == 0) q.push({r[t.id], t.res + 1}), vis[r[t.id]] = 1;
		if(t.id - 1 > 0 && vis[t.id - 1] == 0) q.push({t.id - 1, t.res + 1}), vis[t.id - 1] = 1;
	}

	memset(vis, 0, sizeof(vis));
}

signed main()
{
	int n, q;
	cin >> n >> q;
	for(int i = 1; i <= n; i ++) cin >> r[i];
	int last = 1;
	for(int i = 1; i <= n; i ++)
		if(r[i]) bfs(++siz, i), fo[i] = siz, last = i;
		else to[i] = last;

	while(q--)
	{
		int x, y;
		cin >> x >> y;
		if(to[x] == 0) cout << f[fo[x]][y] << endl;
		else if(to[x] < y) cout << x - y << endl;
		else cout << x - to[x] + f[fo[to[x]]][y] << endl;
	}
	return 0;
}