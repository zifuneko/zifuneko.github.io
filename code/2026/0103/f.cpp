#include<bits/stdc++.h>
using namespace std;

#define int long long
const int MAX = 1e6+5;
const int INF = 0x3f3f3f3f3f3f3f3f;

struct Edge{
    int v, w;
    bool operator>(const Edge& a) const {return w > a.w;}
};
priority_queue<Edge, vector<Edge>, greater<Edge>> q;
int n, l, r, wa=INF, vis[MAX], dis[MAX], w[MAX];

void dijkstra()
{
    memset(dis, 0x3f, sizeof(dis));
    dis[0] = 0;
    q.push({0, 0});

    while(!q.empty())
    {
        int u = q.top().v;
        q.pop();

        if(vis[u]) continue; vis[u] = 1;
        for(int i=1; i<=n; i++)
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
    cin >> n >> l >> r;
    for(int i=1; i<=n; i++)
    {
        cin >> w[i];
        if(w[i] != 0)
        wa = min(w[i], wa);
    }
    dijkstra();
    int ans = 0; for(int i=0; i<wa; i++) 
    {
        if(dis[i] <= r) ans += (r - dis[i]) / wa + 1;
        if(dis[i] < l) ans -= (l - dis[i] - 1) / wa + 1;
    }
    cout << ans;

    return 0;
}