
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define mid ((l + r) >> 1)

const int N = 1e5 + 5;
const int INF = 1e18;
struct Edge { 
    int v, w, id; 
    bool operator> (const Edge& a) const { return w > a.w; };
};
vector<Edge> G[N];
int n, m, s, t, c, ban, vis[N], dis[N];
int maxs = 0, num = 0;
priority_queue<Edge, vector<Edge>, greater<Edge>> q;

void dijkstra() {
    for(int i = 1; i <= n; i++) dis[i] = INF, vis[i] = 0;
    dis[1] = 0; q.push({1, 0, 0});

    while(!q.empty()) {
        int u = q.top().v; q.pop();
        if(vis[u]) continue; vis[u] = 1;
        for(auto [v, w, id] : G[u]) if(id != ban)
            if (dis[v] > dis[u] + w) 
                dis[v] = dis[u] + w,
                q.push({v, dis[v], 0});
    }
    if(dis[n] != INF && maxs < dis[n]) maxs = dis[n], num = 1;
    else if(maxs == dis[n]) num++;
}

signed main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        cin >> s >> t >> c;
        G[s].push_back({t, c, i});
        G[t].push_back({s, c, i});
    }
    for(int i = 1; i <= m; i++) 
        ban = i, dijkstra();
    cout << maxs << ' ' << num << '\n';
    return 0;
}
