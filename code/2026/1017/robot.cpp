
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 3e5 + 5;
const int INF = 0x3f3f3f3f3f3f3f3f;
struct Node { int v, w; };
struct Edge {
    int v, w, p;
    bool operator> (const Edge& a) const { return w > a.w; }
};
vector<Node> G[N];
vector<int> vis[N], dis[N];
int n, m, k, a[N], b[N], ans[N];

int gets(int x, int y) {
    if(x < y) return a[y - 1] - a[x - 1];
    return b[x] - b[y];
}

void dijkstra() {
    priority_queue<Edge, vector<Edge>, greater<Edge>> q;
    dis[1][0] = 0;
    for(int i = 1; i <= (int)G[1].size(); i++) {
        dis[1][i] = gets(1, i);
        q.push({1, dis[1][i], i});
    }
    while(!q.empty()) {
        auto [u, val, p] = q.top(); q.pop();
        if(vis[u][p]) continue;
        vis[u][p] = 1;
        ans[u] = min(ans[u], val);

        int v = G[u][p - 1].v;
        int w = G[u][p - 1].w;
        int cost0 = val + w;
        dis[v][0] = min(dis[v][0], cost0);
        for(int i = 1; i <= (int)G[v].size(); i++) {
            int cost = cost0 + gets(p, i);
            if(cost < dis[v][i]) {
                dis[v][i] = cost;
                q.push({v, cost, i});
            }
        }
    }
    for(int i = 1; i <= n; i++)
        cout << (dis[i][0] == INF ? -1 : dis[i][0]) << ' ';
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int c; cin >> c;
    cin >> n >> m >> k;
    for(int i = 1; i < k; i++) cin >> a[i], a[i] += a[i - 1];
    for(int i = 2; i <= k; i++) cin >> b[i], b[i] += b[i - 1];
    for(int i = 1; i <= n; i++) {
        int d; cin >> d;
        G[i].resize(d);
        dis[i].assign(d + 2, INF);
        vis[i].assign(d + 2, 0);
        for(int j = 0; j < d; j++) {
            int y, z; cin >> y >> z;
            G[i].push_back({y, z});
        }
    } dijkstra();
    return 0;
}