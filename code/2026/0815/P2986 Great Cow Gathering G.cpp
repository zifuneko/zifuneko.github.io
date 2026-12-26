#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
int n,x,y,w,val[N],ans = 1e15,sum[N],cost[N];
struct Edge {int v,w;}; 
vector<Edge> edge[N];
void dfs1(int u,int pre)
{
    sum[u] = val[u];
    for(auto [v,w] : edge[u])
        if(v != pre) {
            dfs1(v,u);
            sum[u] += sum[v];
            cost[u] += cost[v] + sum[v] * w;
        }
}
void u_to_v(int u,int v,int w)
{
    sum[u] -= sum[v];
    cost[u] -= cost[v] + sum[v] * w;

    sum[v] += sum[u];
    cost[v] += cost[u] + sum[u] * w;
}
void dfs2(int u,int pre)
{
    ans = min(ans,cost[u]);
    for(auto [v,w] : edge[u])
        if(v != pre) u_to_v(u,v,w),dfs2(v,u),u_to_v(v,u,w);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    
    for(int i = 1;i < n;++i) {
        cin>>x>>y>>w;
        edge[x].push_back({y,w});
        edge[y].push_back({x,w});
    }
    
    dfs1(1,0);
    dfs2(1,0);
    
    cout<<ans<<endl;
    
    return 0;
}