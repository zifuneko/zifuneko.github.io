#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,m,x,y,dfn[N],low[N],tar_index;
int scc_cnt,scc_color[N],scc_num[N],tar_stack[N],top;
set<int> tar_edge[N],ans[N];
void tarjan(int u)
{
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;

    for(auto v : tar_edge[u])
        if(dfn[v] == 0) tarjan(v),low[u] = min(low[u],low[v]);
        else if(scc_color[v] == 0) low[u] = min(low[u],dfn[v]);

    if(dfn[u] == low[u]) {
        ++scc_cnt;
        int x;
        do {x = tar_stack[top--];scc_color[x] = scc_cnt,ans[scc_cnt].insert(x);} while(u != x);
    }
}
void tar_get()
{
    for(int i = 1;i <= n;++i)
        if(scc_color[i] == 0) tarjan(i);
}
void work()
{
    tar_get();

    cout<<scc_cnt<<endl;
    for(int i = 1;i <= n;++i) {
        if(ans[scc_color[i]].size() == 0) continue;
        for(auto x : ans[scc_color[i]]) cout<<x<<" ";
        cout<<endl;
        ans[scc_color[i]].clear();
    }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i) cin>>x>>y,tar_edge[x].insert(y);
    work();

    return 0;
}