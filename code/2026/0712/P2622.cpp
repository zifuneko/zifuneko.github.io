#include <bits/stdc++.h>
using namespace std;

int n, m, a[105][15], dis[1025], vis[1025];
signed main() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++)
        for(int j = 1; j <= n; j++)
            cin >> a[i][j];

    vector<int> G[1025];
    for(int mask = 0; mask < (1 << n); mask++)
        for(int i = 1; i <= m; i++) {
            int change = mask;
            for(int j = 1; j <= n; j++)
                if(a[i][j] == 1) change &= ~(1 << (j - 1));
                else if(a[i][j] == -1) change |= (1 << (j - 1));
            G[mask].push_back(change);
        }
        
    memset(dis, 0x3f, sizeof dis);
    queue<int> q;
    q.push((1 << n) - 1);
    dis[(1 << n) - 1] = 0, vis[(1 << n) - 1] = 1;
    while(!q.empty()) {
        int u = q.front(); q.pop();
        for(int v : G[u]) {
            if(vis[v]) continue;
            vis[v] = 1;
            dis[v] = dis[u] + 1;
            q.push(v);
        }
    }
    cout << (dis[0] == 0x3f3f3f3f ? -1 : dis[0]);
    return 0;
}