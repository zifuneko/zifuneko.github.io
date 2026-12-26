#include<bits/stdc++.h>
using namespace std;
#define N 41
#define M 18
int n,m,u,v,idx,c[N],w[N],ww[N],cnt[N],id[N],ans[N];
int dp[N][(1 << M)];
vector<vector<int> > edge(N);
void work()
{
    memset(dp,-1,sizeof(dp));
    dp[1][0] = 0;

    int lim = 1ll << idx;
    for(int u = 1;u <= n;++u)
        for(int ww = 0;ww < lim;++ww) {
            int wv = 1ll << c[u];
            if(dp[u][ww] == -1) continue;
            else if(c[u] == -1) dp[u][ww] += w[u];
            else if((ww & wv) == 0) dp[u][ww | wv] = max(dp[u][ww | wv],dp[u][ww] + w[u]);

            ans[u] = max(ans[u],dp[u][ww]);

            for(auto v : edge[u]) dp[v][ww] = max(dp[v][ww],dp[u][ww]);
        }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>c[i],cnt[c[i]]++;
    for(int i = 1;i <= n;++i)
        if(cnt[i] > 1) id[i] = idx++;
        else id[i] = -1;

    for(int i = 1;i <= n;++i) cin>>ww[i];
    for(int i = 1;i <= n;++i) w[i] = ww[c[i]];
    for(int i = 1;i <= n;++i) c[i] = id[c[i]];

    for(int i = 1;i <= m;++i) cin>>u>>v,edge[u].push_back(v);

    work();

    for(int i = 1;i <= n;++i) cout<<ans[i]<<endl;
    
    return 0;
}