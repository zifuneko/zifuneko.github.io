#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2e3+5;
const int INF = 0x3f3f3f3f3f3f3f3f;
struct Edge
{
	int v, w;
	bool operator>(const Edge &a) const {return w > a.w;};
};
vector<Edge> d[MAX];
priority_queue<Edge, vector<Edge>, greater<Edge>> q;
int n, m, s=1, dis[MAX], vis[MAX], ans[MAX];
void dijkstra()
{	
	memset(dis, 0x3f, sizeof(dis));
	dis[s] = 0;
	ans[s] = 1;
	q.push({s, 0});

	while(!q.empty())
	{
		int u = q.top().v; q.pop();
		if(vis[u]) continue; vis[u] = 1;

		for(auto t : d[u])
		{
			if(dis[t.v] > dis[u] + t.w) // 找到更短路径将ans替换
				dis[t.v] = dis[u] + t.w,
				ans[t.v] = ans[u],
				q.push({t.v, dis[t.v]});
			else if(dis[t.v] == dis[u] + t.w) 
				ans[t.v] += ans[u];
		}
	}
}

int g[MAX][MAX];
signed main()
{
	cin.tie(nullptr)->ios::sync_with_stdio(false);

	cin >> n >> m;
	memset(g, 0x3f, sizeof(g));
	for(int i=1; i<=m; i++)
	{
		int x, y, w;
		cin >> x >> y >> w;
		g[x][y] = min(g[x][y], w);
	}
	for(int i=1; i<=n; i++)
		for(int j=1; j<=n; j++)
			if(g[i][j] != INF)
				d[i].push_back({j, g[i][j]});

	dijkstra();
	if(dis[n] == INF) cout << "No answer";
	else cout << dis[n] << ' ' << ans[n] << endl;
	return 0;
}