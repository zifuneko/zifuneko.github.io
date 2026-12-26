#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
const int INF = -1e9;
struct Edge { int u, v, w; };
vector<Edge> e;
int n, m, s, dis[MAX], D, F;

bool BellmanFord() {
    fill(dis, dis + MAX, INF);
    dis[s] = D;
    bool flag = false;
    for(int i = 1; i <= n; i++) {
        flag = false;
        for(auto [u, v, w] : e)
            if(dis[u] == INF) continue;
            else if(dis[u] + w > dis[v]) {
                dis[v] = dis[u] + w;
                flag = true;
            }
        if(!flag) break;
    }
    return !flag;
}

int main()
{
    cin >> D >> m >> n >> F >> s;
    for(int i = 1; i <= m; i++) {
        int u, v; cin >> u >> v;
        e.push_back({u, v, D});
    }
    for(int i = 1; i <= F; i++) {
        int u, v, w; cin >> u >> v >> w;
        e.push_back({u, v, D - w});
    }
    if(BellmanFord()) cout << *max_element(dis + 1, dis + n + 1) << endl;
    else cout << -1 << endl;
}