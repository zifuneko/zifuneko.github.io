#include<bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 0x3f3f3f3f;
int n, m, dis[105][105], cnt[105][105];

signed main()
{
    // freopen("f.in", "r", stdin);
    memset(dis, 0x3f3f3f3f, sizeof(dis));
    cin >> n >> m;
    for(int i=1; i<=m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        dis[u][v] = dis[v][u] = w;
        cnt[u][v] = cnt[v][u] = 1;
    }

    for(int k=1; k<=n; k++)
        for(int i=1; i<=n; i++)
            for(int j=1; j<=n; j++)
            {
                if(dis[i][k] + dis[k][j] < dis[i][j])
                {
                    dis[i][j] = dis[i][k] + dis[k][j];
                    cnt[i][j] = cnt[i][k] * cnt[k][j];
                }
                else if(dis[i][k] + dis[k][j] == dis[i][j])
                    cnt[i][j] += cnt[i][k] * cnt[k][j];
            }
    
    for(int v=1; v<=n; v++)
    {
        double ans=0;
        for(int s=1; s<=n; s++)
        {
            for(int t=1; t<=n; t++)
            {
                if(v == s || v == t || s == t || dis[s][v] + dis[v][t] != dis[s][t]) continue;
                ans += (double)cnt[s][v] * cnt[v][t] / cnt[s][t];
            }
        }
        cout << fixed << setprecision(3) << ans << endl;
    }

    return 0;
}
