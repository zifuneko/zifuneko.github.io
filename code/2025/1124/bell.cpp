
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e5+5;
const int INF = 0x3f3f3f3f3f3f3f3f;
struct Edge{int u, v, w;};
vector<Edge> e;
int n, m, s, dis[MAX];

bool bellmanFord()
{
	memset(dis, 0x3f, sizeof(dis));
	dis[s] = 0;

	bool flag = 0;
	for(int i=1; i<=n; i++)
	{
		flag = false;
		for(auto t : e)
		{
			if(dis[t.u] == INF) continue;
			if(dis[t.v] > dis[t.u] + t.w)
				dis[t.v] = dis[t.u] + t.w,
				flag = true;
		}
		if(flag == false) break;
	}
	return flag;
}

signed main()
{
    cin >> n >> m >> s;
    for(int i=1; i<=m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e.push_back((Edge){u, v, w});
    }
    bellmanFord();
    for(int i=1; i<=n; i++) cout << dis[i] << ' ';

    return 0;
}