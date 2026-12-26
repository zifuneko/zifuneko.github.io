#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,m,x,y,dfn[N],low[N],tar_index,cut_num;
bool is_cut[N];
vector<pair<int,int>> tar_edge[N];
void tarjan(int u,int e_id) 
{
    dfn[u] = low[u] = ++tar_index;

    for(auto [v,id] : tar_edge[u]) {
        if(dfn[v] == 0) {
          tarjan(v,id),low[u] = min(low[u],low[v]);
          if(low[v] > dfn[u]) cut_num++,is_cut[id] = true;
        }
        else if(id != e_id) low[u] = min(low[u],dfn[v]);
    }
}

signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i)  {
        cin>>x>>y;
        tar_edge[x].push_back({y,i});
        tar_edge[y].push_back({x,i});
    }

    for(int i = 1;i <= n;++i)
        if(dfn[i] == 0) tarjan(i,i);

    cout<<cut_num<<endl;
    
    return 0;
}