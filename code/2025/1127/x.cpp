#include<bits/stdc++.h>
using namespace std;
const int MAX = 1e5+5;

struct Edge
{
	int v, w;
	bool operator> (const Edge &a) const {return w > a.w;};
};
int n, m, s=1;
int vis[MAX], dis[MAX];
priority_queue<Edge, vector<Edge>, greater<Edge>> q;
vector<Edge> e[MAX];

void dijkstra()
{
	memset(dis, 0x3f, sizeof(dis));
	dis[s] = 0;
	q.push({s, 0});
	while(!q.empty())
	{
		int u = q.top().v;
		q.pop();
		if(vis[u]) continue;
		vis[u] = 1;
		for(auto t : e[u])
			if(dis[t.v] > dis[u] + t.w)
				dis[t.v] = dis[u] + t.w,
				q.push({t.v, dis[t.v]});
	}
}

signed main()
{
    cin >> n >> m >> s;

    for(int i=1; i<=m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back((Edge){v, w});
    }
    dijkstra();
    for(int i=1; i<=n; i++) cout << dis[i] << ' ';

    return 0;
}