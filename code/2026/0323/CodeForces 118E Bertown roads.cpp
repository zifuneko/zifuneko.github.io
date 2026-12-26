// LUOGU_RID: 170526856
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,m,x[N],y[N],dfn[N],low[N],tar_index,dir[N];
bool vis[N];
struct Edge {int v,id,dir;};
vector<Edge> tar_edge[N];
bool tarjan(int u,int e_id) 
{
    dfn[u] = low[u] = ++tar_index;

    for(auto [v,id,dir] : tar_edge[u]) {
        if(dfn[v] == 0) {
          if(tarjan(v,id) == false) return false;
          low[u] = min(low[u],low[v]);
          if(low[v] > dfn[u]) return false;
        }
        else if(e_id != id) low[u] = min(low[u],dfn[v]);
    }
    return true;
}
void dfs(int u)
{
    for(auto [v,id,d] : tar_edge[u])
        if(dir[id] == 0) {
            dir[id] = d;
            if(vis[v] == false) vis[v] = true,dfs(v);
        }
}
void work()
{
    if(tarjan(1,0) == false) cout<<0<<'\n';
    else {
        dfs(1);
        for(int i = 1;i <= m;++i) {
            if(dir[i] == 1) cout<<x[i]<<" "<<y[i]<<'\n';
            else cout<<y[i]<<" "<<x[i]<<'\n';
        }
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i) {
        cin>>x[i]>>y[i];
        tar_edge[x[i]].push_back({y[i],i,1});
        tar_edge[y[i]].push_back({x[i],i,2});
    }

    work();
    
    return 0;
}