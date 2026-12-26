
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
vector<pair<int, int>> G[N];
int in[N], out[N];
// dis[i] 表示到 i 点的期望路径长度， p[i] 代表到 i 点的概率
double dis[N], p[N];
signed main() {
    int n, m; cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        G[u].push_back({v, w});
        out[u]++, in[v]++;
    }
    queue<int> q;
    q.push(1); p[1] = 1;
    while(!q.empty()) {
        int u = q.front(); q.pop();
        if(out[u] == 0) continue;
        for(auto [v, w] : G[u]) {
            p[v] += p[u] / out[u];
            dis[v] += (dis[u] + w) * p[u] / out[u];
            if(--in[v] == 0) dis[v] /= p[v], q.push(v);
        }
    }
    cout << fixed << setprecision(2) << dis[n] << endl;
    return 0;
}