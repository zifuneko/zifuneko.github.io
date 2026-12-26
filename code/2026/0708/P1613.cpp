#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 55;
// dp[i][j][p] 表示从 i 走 2^p km 是否可以到达 j （bool）
int n, m, vis[N], dis[N]; 
bool dp[N][N][31];
vector<int> G[N];

signed main() {
    cin >> n >> m;
    for(; m; m--) { int u, v; cin >> u >> v; dp[u][v][0] = 1; }
    for(int p = 1; p <= 30; p++)
        for(int i = 1; i <= n; i++)
            for(int j = 1; j <= n; j++) 
                    for(int k = 1; k <= n; k++)
                        dp[i][j][p] = max(dp[i][j][p], (dp[i][k][p - 1] && dp[k][j][p - 1]));

    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++) 
            for(int p = 0; p <= 30; p++)
                if(dp[i][j][p]) { G[i].push_back(j); break; }
    
    memset(dis, 0x3f, sizeof(dis));
    queue<int> q;
    q.push(1); dis[1] = 0; vis[1] = 1;
    while(!q.empty()) {
        int u = q.front(); q.pop();
        for(int v : G[u])
            if(!vis[v])
                dis[v] = dis[u] + 1,
                q.push(v), vis[v] = 1;
    }
    cout << dis[n];

    return 0;
}