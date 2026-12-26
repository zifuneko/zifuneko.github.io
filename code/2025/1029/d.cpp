#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
const int INF = 0x3f3f3f3f;
int n, m, s, t;
struct Edge{
	int v, w;
	bool operator>(const Edge &a) const {return w > a.w;};
};
priority_queue<Edge, vector<Edge>, greater<Edge>> q;
vector<Edge> G[MAX];

int vis[MAX], dis[MAX];
void dijkstra()
{
	memset(dis, 0x3f, sizeof(dis));
	dis[s] = 0; q.push({s, 0});
	while(!q.empty())
	{
		int u = q.top().v;
		q.pop();
		if(vis[u]) continue;
		vis[u] = 1;
		for(auto t : G[u])
			if(dis[t.v] > max(dis[u], t.w))
				dis[t.v] = max(dis[u], t.w),
				q.push({t.v, dis[t.v]});
	}
}

signed main()
{
	cin >> n >> m >> s >> t;
	for(int i=1; i<=m; i++)
	{
		int u, v, w;
		cin >> u >> v >> w;
		G[u].push_back({v, w});
		G[v].push_back({u, w});
	}
	dijkstra();
	cout << dis[t] << endl;
	return 0;
}