#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 505;
char mp[N][N];
int vis[N][N], dis[N][N];
struct Node { int x, y; };
signed main() {
    freopen("matrix.in", "r", stdin);
    freopen("matrix.out", "w", stdout);
    int n, m; cin >> n >> m;
    for(int i = 1; i <= n; i++) 
        for(int j = 1; j <= m; j++)
            cin >> mp[i][j];
    queue<Node> q;
    q.push({1, 1});
    memset(dis, 0x3f, sizeof(dis));
    dis[1][1] = 0;
    int flag = 0;
    while(!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        if(x == m && y == n) flag = 1;
        if(!(x > 0 && x <= m && y > 0 && y <= n)) continue;
        cout << x << " " << y << " " << dis[x][y] << endl;
        if(mp[x][y] == 'W') {
            if(dis[x - 1][y] > dis[x][y])
                dis[x - 1][y] = dis[x][y],
                q.push({x - 1, y});
            if(dis[x][y + 1] > dis[x][y] + 1)
                dis[x][y + 1] = dis[x][y] + 1,
                q.push({x, y + 1});
            if(dis[x + 1][y] > dis[x][y] + 2)
                dis[x + 1][y] = dis[x][y] + 2,
                q.push({x + 1, y});
            if(dis[x][y - 1] > dis[x][y] + 3)
                dis[x][y - 1] = dis[x][y] + 3,
                q.push({x, y - 1});
        } else if(mp[x][y] == 'E') {
            if(dis[x + 1][y] > dis[x][y])
                dis[x + 1][y] = dis[x][y],
                q.push({x + 1, y});
            if(dis[x][y - 1] > dis[x][y] + 1)
                dis[x][y - 1] = dis[x][y] + 1,
                q.push({x, y - 1});
            if(dis[x - 1][y] > dis[x][y] + 2)
                dis[x - 1][y] = dis[x][y] + 2,
                q.push({x - 1, y});
            if(dis[x][y + 1] > dis[x][y] + 3)
                dis[x][y + 1] = dis[x][y] + 3,
                q.push({x, y + 1});
        } else if(mp[x][y] == 'N') {
            if(dis[x][y + 1] > dis[x][y])
                dis[x][y + 1] = dis[x][y],
                q.push({x, y + 1});
            if(dis[x + 1][y] > dis[x][y] + 1)
                dis[x + 1][y] = dis[x][y] + 1,
                q.push({x + 1, y});
            if(dis[x][y - 1] > dis[x][y] + 2)
                dis[x][y - 1] = dis[x][y] + 2,
                q.push({x, y - 1});
            if(dis[x - 1][y] > dis[x][y] + 3)
                dis[x - 1][y] = dis[x][y] + 3,
                q.push({x - 1, y});
        } else if(mp[x][y] == 'S') {
            if(dis[x][y - 1] > dis[x][y])
                dis[x][y - 1] = dis[x][y],
                q.push({x, y - 1});
            if(dis[x - 1][y] > dis[x][y] + 1)
                dis[x - 1][y] = dis[x][y] + 1,
                q.push({x - 1, y});
            if(dis[x][y + 1] > dis[x][y] + 2)
                dis[x][y + 1] = dis[x][y] + 2,
                q.push({x, y + 1});
            if(dis[x + 1][y] > dis[x][y] + 3)
                dis[x + 1][y] = dis[x][y] + 3,
                q.push({x + 1, y});
        } else continue;
    }
    cout << (flag ? dis[n][m] : -1);
    return 0;
}