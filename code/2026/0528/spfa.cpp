
#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
struct Edge { int v, w; };
vector<Edge> e[MAX];
int n, m, s;
int dis[MAX]; // 最短距离
int cnt[MAX]; // 入队次数，用于判负环
bool vis[MAX]; // 是否在队列中

bool SPFA() {
    fill(dis, dis + MAX, 0x3f3f3f3f);
    queue<int> q;
    dis[s] = 0; q.push(s); cnt[s]++; vis[s] = true;
    while(!q.empty()) { // 不断松弛直到队列为空
        int u = q.front(); q.pop(); vis[u] = false;
        for(auto [v, w] : e[u]) { // 遍历 u 的所有邻边
            if(dis[u] + w < dis[v]) { // 松弛操作
                dis[v] = dis[u] + w;
                if(!vis[v]) {
                    q.push(v); vis[v] = true; cnt[v]++;
                    if(cnt[v] > n + 1) return true; // 入队次数超过 n 说明有负环
                }
            }
        }
    }
    return false; // （返回 false 表示无负环）
}

int main()
{
    int t; cin >> t;
    while(t--) {
        cin >> n >> m;
        s = 0; for(int i = 1; i <= n; i++) 
            e[0].push_back({i, 0});
        for(int i = 1; i <= m; i++) {
            int l, r, w; cin >> l >> r >> w;
            e[l - 1].push_back({r, w});
            e[r].push_back({l - 1, -w});
        }

        if(SPFA()) cout << "false" << endl;
        else cout << "true" << endl;
        memset(cnt, 0, sizeof(cnt));
        memset(vis, 0, sizeof(vis));
        for(int i = 0; i <= n + 1; i++) e[i].clear();
    }
    return 0;
}