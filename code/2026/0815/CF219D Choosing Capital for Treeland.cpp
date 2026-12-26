#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,x,y,dp[N];
vector<pair<int,int>> edge[N];
void dfs1(int u,int pre)
{
    for(auto [v,dir] : edge[u])
        if(v != pre)  dfs1(v,u),dp[u] += dp[v] + (dir == -1);
}
void dfs2(int u,int pre)
{
    for(auto [v,dir] : edge[u])
        if(v != pre) {
            dp[v] = (dir == 1 ? dp[u] + 1 : dp[u] - 1);
            dfs2(v,u);
        }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back({y,1});
        edge[y].push_back({x,-1});
    }

    dfs1(1,0);
    dfs2(1,0);

    int minn = *min_element(dp + 1,dp + n + 1);

    cout<<minn<<endl;
    for(int i = 1;i <= n;++i)
        if(minn == dp[i]) cout<<i<<" ";
    cout<<endl;

    return 0;
}