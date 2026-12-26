#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
int n,x,y,val[N],dp[N],ans[N];
vector<int> edge[N];
void dfs1(int u,int pre)
{
    dp[u] = val[u];
    for(auto v : edge[u]) 
        if(v != pre) dfs1(v,u),dp[u] += max(0ll,dp[v]);
}

void dfs2(int u,int pre,int sum)
{
    ans[u] = dp[u] + sum;
    for(auto v : edge[u]) 
        if(v != pre) dfs2(v,u,max(0ll,ans[u] - max(0ll,dp[v])));
}

signed main()
{
    ios::sync_with_stdio(false);
 
    cin>>n;
    for(int i = 1;i <= n;++i) {
        cin>>val[i];
        if(val[i] == 0) val[i] = -1;
    }

    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }

    dfs1(1,0);
    dfs2(1,0,0);

    for(int i = 1;i <= n;++i) cout<<ans[i]<<" ";
    cout<<endl;

    return 0;
}