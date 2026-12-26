#include<bits/stdc++.h>
using namespace std;
const int MAX = 1e4 + 5;
const long long INF = 1e18;
 
struct Edge
{
	int v; // 边的终点
	int next; // 下一条边的索引
	long long flow; // 流量
}
e[2 * MAX];
int head[MAX]; // head[u]：节点u的第一条边的索引
int tot = -1; // 当前边的数量
int dis[MAX], cur[MAX], n, m, s, t;

inline void addedge(int u, int v, long long c)
{
	e[++tot] = {v, head[u], c}; head[u] = tot;
	e[++tot] = {u, head[v], 0}; head[v] = tot;
}

bool bfs()
{
	memcpy(cur, head, sizeof(cur));
	memset(dis, 0, sizeof(dis));
	queue<int> q;
	q.push(s), dis[s] = 1;
	while(!q.empty())
	{
		int u = q.front(); q.pop();
		for(int i = head[u]; ~i; i = e[i].next)
		{
			int v = e[i].v;
			if(!dis[v] && e[i].flow)
			{
				dis[v] = dis[u] + 1;
				if(v == t) return true;
				q.push(v);
			}
		}
	}
	return false;
}

long long dfs(int u, long long flow)
{
	if(u == t || !flow) return flow;
	long long rest = flow;
	for(int &i = cur[u]; ~i; i = e[i].next)
	{
		int v = e[i].v;
		if(dis[v] == dis[u] + 1 && e[i].flow)
		{
			long long k = dfs(v, min(rest, e[i].flow));
			if(!k) dis[v] = 0;
			e[i].flow -= k;
			e[i ^ 1].flow += k;
			if(!(rest -= k)) break;
		}
	}
	return flow - rest;
}

long long Dinic()
{
	long long maxFlow = 0;
	while(bfs()) maxFlow += dfs(s, INF);
	return maxFlow;
}

int main()
{
	memset(head, -1, sizeof(head)); 
	cin >> n >> m >> s >> t;
	for(int i = 1; i <= m; i++)
	{
		int u, v, w;
		cin >> u >> v >> w;
		addedge(u, v, w);
	}
	cout << Dinic();
	return 0;
}