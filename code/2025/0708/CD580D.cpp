
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 262150;
const int M = 310;
int n, m, k, dp[N][M], dis[N][M], num[M], val[M];

int solve()
{
    for(int i=1; i<(1ll << n); i++) num[i] = num[i & (i-1)] + 1;
    for(int u=1, wu=1; u<=n; u++, wu<<=1) dp[wu][u] = val[u];

    for(int i=0; i < (1ll << n); i++)
        for(int u=1, wu=1; u<=n; u++, wu<<=1)
            if((i & wu) > 0)
                for(int v=1, wv=1; v<=n; v++, wv<<=1)
                    if((i & wv) == 0)
                        dp[i | wv][v] = max(dp[i | wv][v], dp[i][u]+dis[u][v]+val[v]);
    int ans = 0;
    for(int i=0; i<(1ll << n); i++)
        for(int u=1; u<=n; u++)
            if(num[i] == m)
                ans = max(ans, dp[i][u]);
    return ans;
}

signed main()
{
    ios::sync_with_stdio(false);

    cin >> n >> m >> k;
    for(int i=1; i<=n; i++) cin >> val[i];
    for(int i=1; i<=k; i++)
    {
        int u, v;
        cin >> u >> v;
        cin >> dis[u][v];
    }

    cout << solve() << endl;

    return 0;
}
