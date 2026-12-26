#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 10010

int n,m,s,x[N],y[N],dfn[N],low[N],tar_index;
int scc_cnt,scc_color[N],scc_num[N],tar_stack[N],top,scc_in[N];
bool in_stack[N];
vector<int> tar_edge[N];

void tarjan(int u)
{
    low[u] = dfn[u] = ++tar_index;
    tar_stack[++top] = u;
    in_stack[u] = true;

    for(auto v : tar_edge[u])
        if(dfn[v] == 0) tarjan(v),low[u] = min(low[u],low[v]);
        else if(in_stack[v] == true) low[u] = min(low[u],dfn[v]);

    if(dfn[u] == low[u]) {
        ++scc_cnt;
        int x;
        do {
            x = tar_stack[top--];
            in_stack[x] = false;
            scc_color[x] = scc_cnt;
        } while(u != x);
    }
}

void tar_get()
{
    for(int i = 1;i <= n;++i)
        if(scc_color[i] == 0) tarjan(i);

    for(int i = 1;i <= n;++i) scc_num[scc_color[i]]++;

    for(int i = 1;i <= m;++i) 
        if(scc_color[x[i]] != scc_color[y[i]]) 
            scc_in[scc_color[y[i]]]++;
}

signed main()
{
    cin>>n>>m>>s;
    for(int i = 1;i <= m;++i) {
        cin>>x[i]>>y[i];
        tar_edge[x[i]].push_back(y[i]);
    }
    
    tar_get();

    int ans = 0;
    for(int i = 1;i <= scc_cnt;++i)
        if(scc_in[i] == 0) ans++;
    if(scc_in[scc_color[s]] == 0) ans--; 
    cout<<max(0ll,ans)<<endl;

    return 0;
}
