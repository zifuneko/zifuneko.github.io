#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200100
int n,k,x,y,dp[N],sum[N][6],ans;
vector<int> edge[N];
void dfs1(int u,int pre)
{
    sum[u][0] = 1;
    for(auto v : edge[u])
        if(v != pre) {
            dfs1(v,u);
            dp[u] += dp[v] + sum[v][0];
            for(int i = 0;i < k;++i) sum[u][i] += sum[v][(i + 1) % k];
        }
}
void dfs2(int u,int pre)
{
    ans += dp[u];
    for(auto v : edge[u])
        if(v != pre) {
            dp[u] -= dp[v] + sum[v][0];
            for(int i = 0;i < k;++i) sum[u][i] -= sum[v][(i + 1) % k];
            dp[v] += dp[u] + sum[u][0];
            for(int i = 0;i < k;++i) sum[v][i] += sum[u][(i + 1) % k];
            dfs2(v,u);
            dp[v] -= dp[u] + sum[u][0];
            for(int i = 0;i < k;++i) sum[v][i] -= sum[u][(i + 1) % k];
            dp[u] += dp[v] + sum[v][0];
            for(int i = 0;i < k;++i) sum[u][i] += sum[v][(i + 1) % k];
        }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>k;
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }

    dfs1(1,0);
    dfs2(1,0);

    cout<<ans / 2<<endl;

    return 0;
}