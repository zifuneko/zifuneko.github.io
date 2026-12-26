#include <bits/stdc++.h>
using namespace std;

const int MAX = 2e5 + 5;
const int INF = 0x3f3f3f3f;

struct Edge
{
    int v, w;
    bool operator>(const Edge &a) const { return w > a.w; }
};
priority_queue<Edge, vector<Edge>, greater<Edge>> q;
vector<Edge> e[MAX];
int n, m, k, vis[MAX], dis[MAX], cnt = 0, ans = 0;

void prim()
{
    memset(dis, 0x3f, sizeof(dis));
    dis[1] = 0;
    q.push({1, 0});

    while (!q.empty())
    {
        if (cnt == n) break; // 已经选够 n 个点，MST 构建完成
        int u = q.top().v;
        int s = q.top().w;
        q.pop();

        if (vis[u]) continue;
        vis[u] = 1; // 标记 u 加入 MST
        ++cnt, ans += s; // 已选点数 +1，增加贡献
        for (auto [v, w] : e[u])
            if (w < dis[v])
                dis[v] = w, q.push({v, w});
    }
}

signed main()
{
    cin >> n;

    for (int i = 1; i <= n; i++)
    {
        int u, v;
        cin >> u >> v >> w;
        e[u].push_back((Edge){v, w});
        e[v].push_back((Edge){u, w});
    }
    prim();
    if (cnt == n)
        cout << ans;
    else
        cout << "No MST";

    return 0;
}
