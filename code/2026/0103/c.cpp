#include<bits/stdc++.h>
using namespace std;

#define int long long
const int MAX = 1e5+5;
const int INF = LONG_LONG_MAX;

struct Edge{
    int v, w;
    bool operator>(const Edge& a) const {return w > a.w;}
};
priority_queue<Edge, vector<Edge>, greater<Edge>> q;
int m, wa=INF, vis[MAX], dis[MAX], w[10];

void dijkstra()
{
    for(int i=0; i<wa; i++) dis[i] = INF, vis[i] = 0;
    dis[0] = 0;
    q.push({0, 0});

    while(!q.empty())
    {
        int u = q.top().v;
        q.pop();

        if(vis[u]) continue; vis[u] = 1;
        for(int i=1; i<=3; i++)
        {
            int t = (u + w[i]) % wa;
            if (dis[t] > dis[u] + w[i]) 
                dis[t] = dis[u] + w[i], 
                q.push({t, dis[t]});
        }
    }
}

signed main()
{
    cin >> m;
    for(int i=1; i<=3; i++) cin >> w[i], wa = min(w[i], wa);
    if(w[1] == 1 || w[2] == 1 || w[3] == 1) cout << m, exit(0);
    m--; dijkstra();
    int ans = 0; for(int i=0; i<wa; i++) 
        if(dis[i] <= m) ans += (m - dis[i]) / wa + 1;
    cout << ans;

    return 0;
}