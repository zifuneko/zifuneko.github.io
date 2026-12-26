#include<bits/stdc++.h>
using namespace std;
#define N 1000010
#define M 32
int n,m,q,x,y,dfn[N],low[N],tar_index,tar_stack[N],top,cnt;
int dep[N],f[N][M],sum[N];
vector<int> tar_edge[N],rs_edge[N];
void rs_add(int x,int y) {rs_edge[x].push_back(y);rs_edge[y].push_back(x);}
void rs_tarjan(int u,int pre) 
{
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;
    for(auto v : tar_edge[u]) 
        if(v == pre) continue;
        else if(dfn[v] == 0) {
            rs_tarjan(v,u);
            low[u] = min(low[u],low[v]);
            if(low[v] >= dfn[u]) {
                rs_add(u,++cnt);
                do {rs_add(tar_stack[top],cnt);} while(tar_stack[top--] != v);
            }
        } 
        else low[u] = min(low[u],dfn[v]);
}
void dfs(int u,int pre)
{
    f[u][0] = pre;
    dep[u] = dep[pre] + 1;
    sum[u] = sum[pre] + (u > n);

    for(int i = 1;i <= 30;++i) f[u][i] = f[f[u][i - 1]][i - 1];

    for(auto v : rs_edge[u]) 
        if(v != pre) dfs(v,u);
}
int lca(int x,int y)
{
    if(dep[x] > dep[y]) swap(x,y);
    for(int i = 30;i >= 0;--i)
        if(dep[f[y][i]] >= dep[x]) y = f[y][i];
    if(y == x) return x;

    for(int i = 30;i >= 0;--i)
        if(f[y][i] != f[x][i]) y = f[y][i],x = f[x][i];
    return f[x][0];
}


void work()
{
    cnt = n;
    for(int i = 1;i <= n;++i)
        if(!dfn[i]) rs_tarjan(i,0);
    dfs(1,0);
}
int cal(int x,int y)
{
    int c = lca(x,y);
    return sum[x] + sum[y] - 2 * sum[c] + (c > n);
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>m>>q;
    for(int i = 1;i <= m;++i) {
        cin>>x>>y;
        tar_edge[x].push_back(y);
        tar_edge[y].push_back(x);
    }

    work();
    
    while(q--) {
        cin>>x>>y;
        cout<<cal(x,y)<<'\n';
    }

    return 0;