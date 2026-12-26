#include<bits/stdc++.h>
using namespace std;

#define int long long
const int MAX = 1e4+5;
// const int INF = (1<<31)-1;

struct Edge{
    int v, w, cnt;
    bool operator>(const Edge& a) const {return w > a.w;}
};
priority_queue<Edge, vector<Edge>, greater<Edge>> q;
vector<Edge> e[MAX];
int n, m, k, s, t, vis[MAX][15], dis[MAX][15]; 
// dis[i][j]: 到点 i 用了 j 次免费权的最小距离

void dijkstra()
{
    memset(dis, 0x3f3f3f3f, sizeof dis);
    dis[s][0] = 0;
    q.push({s, 0, 0});

    while(!q.empty())
    {
        auto u = q.top();
        q.pop();

        if(vis[u.v][u.cnt]) continue;
        vis[u.v][u.cnt] = true;

        for(auto t : e[u.v])
        {
            if(u.cnt < k && dis[t.v][u.cnt+1] > dis[u.v][u.cnt]) // 情况1: 使用免费通行权 (如果还有剩余)
                dis[t.v][u.cnt+1] = dis[u.v][u.cnt],
                q.push({t.v, dis[t.v][u.cnt+1], u.cnt+1});
            if(dis[t.v][u.cnt] > dis[u.v][u.cnt] + t.w) // 情况2: 正常支付费用
                dis[t.v][u.cnt] = dis[u.v][u.cnt] + t.w,
                q.push({t.v, dis[t.v][u.cnt], u.cnt});
        }

    }
}

signed main()
{
    cin >> n >> m >> k;
    cin >> s >> t;

    for(int i=1; i<=m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back((Edge){v, w});
        e[v].push_back((Edge){u, w});
    }
    dijkstra();

    int ans=0x3f3f3f3f; for (int i = 0; i <= k; i++)
        ans = min(ans, dis[t][i]);
    cout << ans;

    return 0;
}