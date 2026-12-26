#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 200010
int n,m,x[N],y[N],val[N];
int dfn[N],low[N],tar_stack[N],top,tar_index;
int scc_cnt,scc_color[N],scc_sum[N],scc_in[N],dp[N];
vector<int> tar_edge[N],edge[N];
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
        do {x = tar_stack[top--];scc_color[x] = scc_cnt;} while(u != x);
    }
}
void tar_get()
{
    for(int i = 1;i <= n;++i)
        if(scc_color[i] == 0) tarjan(i);

    for(int i = 1;i <= n;++i) scc_sum[scc_color[i]] += val[i];
    
    for(int i = 1;i <= m;++i) 
        if(scc_color[y[i]] != scc_color[x[i]]) 
            scc_in[scc_color[x[i]]]++,edge[scc_color[y[i]]].push_back(scc_color[x[i]]);
}
void kahn() 
{
    queue<int> sk;
    for(int i = 1;i <= scc_cnt;++i)
        if(scc_in[i] == 0) sk.push(i);
    
    while(sk.empty() == false) {
        int u = sk.front();
        sk.pop();
        dp[u] += scc_sum[u];

        for(auto v : edge[u]) {
            dp[v] = max(dp[v],dp[u]);
            if(--scc_in[v] == 0) sk.push(v);
        }
    }
}
int work()
{       
    tar_get();

    kahn();

    return *max_element(dp + 1,dp + scc_cnt + 1);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= m;++i) cin>>x[i]>>y[i],tar_edge[y[i]].push_back(x[i]);
    cout<<work()<<endl;

    return 0;
}