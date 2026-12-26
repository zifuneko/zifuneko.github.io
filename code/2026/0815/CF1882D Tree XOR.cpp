#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
int t,n,x,y,dp[N],val[N],sum[N],ans[N];
vector<int> edge[N];
void dfs1(int u,int pre)
{
    sum[u] = 1;
    for(auto v : edge[u])
        if(v != pre) {
            dfs1(v,u);
            sum[u] += sum[v];
            dp[u] += dp[v] + sum[v] * (val[u] ^ val[v]);
        }
}
void dfs2(int u,int pre)
{
    ans[u] = dp[u];
    for(auto v : edge[u])
        if(v != pre) {
            dp[u] -= dp[v] + sum[v] * (val[u] ^ val[v]);
            sum[u] = n - sum[v];
            sum[v] = n;
            dp[v] += dp[u] + sum[u] * (val[u] ^ val[v]);
            dfs2(v,u);
            dp[v] -= dp[u] + sum[u] * (val[u] ^ val[v]);
            sum[v] = n - sum[u];
            sum[u] = n;
            dp[u] += dp[v] + sum[v] * (val[u] ^ val[v]);
        }
}
signed main()
{
    ios::sync_with_stdio(false);
 
    cin>>t;
    while(t--) {
        cin>>n;
        for(int i = 1;i <= n;++i) cin>>val[i];
        for(int i = 1;i < n;++i) {
            cin>>x>>y;
            edge[x].push_back(y);
            edge[y].push_back(x);
        }
 
        dfs1(1,0);
 
        dfs2(1,0);
 
        for(int i = 1;i <= n;++i) cout<<ans[i]<<" ";
        cout<<endl;
 
        for(int i = 1;i <= n;++i) edge[i].clear(),ans[i] = dp[i] = 0;
    }
 
    return 0;
}