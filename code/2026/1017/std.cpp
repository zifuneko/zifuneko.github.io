
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 3e5 + 5;
const int INF = 0x3f3f3f3f3f3f3f3f;

struct Node {
    int v, w;
};

struct Edge {
    int v, w, p;
    bool operator>(const Edge& a) const {
        return w > a.w;
    }
};

vector<Node> G[N];
vector<int> dis[N], vis[N];
int n, m, k, a[N], b[N];

int gs(int x, int y) {
    if(x < y) return a[y - 1] - a[x - 1];
    return b[x] - b[y];
}

void dijkstra() {
    priority_queue<Edge, vector<Edge>, greater<Edge>> q;

    for(int i = 1; i <= (int)G[1].size(); i++) {
        dis[1][i] = gs(1, i);
        q.push({1, dis[1][i], i});
    }

    while(!q.empty()) {
        auto [u, val, p] = q.top();
        q.pop();

        if(vis[u][p]) continue;
        vis[u][p] = 1;

        int v = G[u][p - 1].v;
        int w = G[u][p - 1].w;
        int cost0 = val + w;

        dis[v][0] = min(dis[v][0], cost0);

        for(int i = 1; i <= (int)G[v].size(); i++) {
            int cost = cost0 + gs(p, i);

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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c;
    cin >> c >> n >> m >> k;

    for(int i = 1; i < k; i++) {
        cin >> a[i];
        a[i] += a[i - 1];
    }

    for(int i = 2; i <= k; i++) {
        cin >> b[i];
        b[i] += b[i - 1];
    }

    for(int i = 1; i <= n; i++) {
        int d;
        cin >> d;

        G[i].resize(d);
        dis[i].assign(d + 1, INF);
        vis[i].assign(d + 1, 0);

        for(int j = 0; j < d; j++)
            cin >> G[i][j].v >> G[i][j].w;
    }

    dis[1][0] = 0;
    dijkstra();

    return 0;
}
