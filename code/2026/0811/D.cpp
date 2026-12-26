#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
vector<pair<int, int>> G[N];
priority_queue<pair<int, int>, vector<pair<int,int>>, greater<pair<int,int>>> q;
int n, m, c, s, e, vis[N], dis[N];

void dijkstra() {
    memset(dis, 0x3f, sizeof dis);
    dis[s] = 0;
    q.push({0, s});
    while (!q.empty()) {
        auto u = q.top().second; q.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        for(auto [w, v] : G[u])
            if(dis[u] + w < dis[v])
                dis[v] = dis[u] + w,
                q.push({dis[u] + w, v});
    }
}

signed main() {
    cin >> n >> m >> c;
    for(int i = 1; i <= m; i++) {
        int f, t, v;
        cin >> f >> t >> v;
        G[f].push_back({v, t});
    }
    for(int i = 0; i <= n; i++)
        for(int a = 1, wa = 1; a <= 20; a++, wa <<= 1) {
            if((wa ^ i) > n) continue;
            G[i].push_back({wa * c, (wa ^ i)});
        }
    cin >> s >> e;
    dijkstra();
    cout << dis[e] << endl;

    return 0;
}