#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,m,x,y,dfn[N],low[N],tar_index,cut_num;
bool is_cut[N];
vector<int> tar_edge[N];
void tarjan(int u,int root) 
{
    dfn[u] = low[u] = ++tar_index;

    int son = 0;
    for(int v : tar_edge[u]) {
        if(dfn[v] == 0) {
          son++,tarjan(v,root),low[u] = min(low[u],low[v]);
          if(low[v] >= dfn[u] && u != root) cut_num += 1 - is_cut[u],is_cut[u] = true;
        }
        else low[u] = min(low[u],dfn[v]);
    }
    if(son >= 2 && u == root) cut_num += 1 - is_cut[u],is_cut[u] = true;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i)  {
        cin>>x>>y;
        tar_edge[x].push_back(y);
        tar_edge[y].push_back(x);
    }

    for(int i = 1;i <= n;++i)
        if(dfn[i] == 0) tarjan(i,i);

    cout<<cut_num<<endl;
    for(int i = 1;i <= n;++i) 
        if(is_cut[i] == true) cout<<i<<" ";
    cout<<endl;
    
    return 0;
}