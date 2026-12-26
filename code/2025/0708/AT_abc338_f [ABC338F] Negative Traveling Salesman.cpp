
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e6+5;
const int M = 21;
int n, m, dp[N][M], dis[N][M];

void floyd()
{
    for(int k=1; k<=n; k++)
        for(int u=1; u<=n; u++)
            for(int v=1; v<=n; v++)
                dis[u][v] = min(dis[u][v], dis[u][k] + dis[k][v]);
}

int solve()
{
    memset(dp, 0x3f, sizeof(dp));
    // dp[i][j]表示走过的点状态为 i，当前停在 j 点的最小权值和。
    for(int u=1, wu=1; u<=n; u++, wu<<=1) dp[wu][u] = 0;

    for(int i=0; i < (1ll << n); i++)
        for(int u=1, wu=1; u<=n; u++, wu<<=1)
            if((i & wu) > 0) // u 是块中的点
                for(int v=1, wv=1; v<=n; v++, wv<<=1)
                    if((i & wv) == 0) // v 是块外的点
                        dp[i | wv][v] = min(dp[i | wv][v], dp[i][u]+dis[u][v]);
    return *min_element(dp[(1ll << n)-1] + 1, dp[(1ll << n) - 1] + n + 1);
}

signed main()
{
    ios::sync_with_stdio(false);

    memset(dis, 0x3f, sizeof(dis));
    cin >> n >> m;
    for(int i=1; i<=m; i++)
    {
        int u, v;
        cin >> u >> v;
        cin >> dis[u][v];
    }
    floyd();

    int ans = solve();
    if(ans > 1e15) cout << "No" << endl;
    else cout << ans << endl;

    return 0;
}
