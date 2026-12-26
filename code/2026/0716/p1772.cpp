#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2005;
// dp[i] 表示前 i 天的最小费用
int dp[N], n, m, k, e, ban[N], cost[N][N];
struct Time { int id, l, r; }; vector<Time> state;
struct Node { 
    int v, w;
    bool operator> (const Node& a) const { return w > a.w; }
}; vector<Node> G[N];

int vis[N], dis[N];
int dijkstra() {
    memset(dis, 0x3f, sizeof(dis));
    memset(vis, 0, sizeof(vis));
    priority_queue<Node, vector<Node>, greater<Node>> q;
    dis[1] = 0;
    q.push({1, 0});
    while(!q.empty()) {
        auto u = q.top().v; q.pop();
        if(vis[u]) continue;
        vis[u] = 1;
        for(auto [v, w] : G[u]) {
            if(ban[v]) continue;
            if(dis[u] + w < dis[v]) {
                dis[v] = dis[u] + w;
                q.push({v, dis[v]});
            }
        }
    }
    return dis[m];
}

signed main() {
    cin >> n >> m >> k >> e;
    for(int i = 1; i <= e; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        G[u].push_back({v, w});
        G[v].push_back({u, w});
    }
    int d; cin >> d;
    for(int i = 1; i <= d; i++) {
        int p, l, r; cin >> p >> l >> r;
        state.push_back({p, l, r});
    }

    for(int i = 1; i <= n; i++) { // 枚举天数
        memset(ban, 0, sizeof(ban));
        for(int j = i; j >= 1; j--) { // 枚举断点
            for(auto [p, l, r] : state)
                if(j >= l && j <= r) ban[p] = 1;
            cost[j][i] = dijkstra();
            if(cost[j][i] != 0x3f3f3f3f3f3f3f3f) cost[j][i] *= (i - j + 1);
        }
        dp[i] = cost[1][i];
        for(int j = 1; j < i; j++)
            dp[i] = min(dp[i], dp[j] + cost[j + 1][i] + k);
    }
    cout << dp[n];
    return 0;
}
