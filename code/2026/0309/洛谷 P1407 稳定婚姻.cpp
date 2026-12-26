#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,m,xx[N],yy[N],dfn[N],low[N],tar_index,cnt;
int scc_cnt,scc_color[N],scc_num[N],tar_stack[N],top;
string x,y;
map<string,int> sk;
vector<int> tar_edge[N];
int cal(string &w)
{
    if(sk.find(w) == sk.end()) sk[w] = ++cnt;
    return sk[w];
}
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
void work()
{
    for(int i = 1;i <= cnt;++i)
        if(dfn[i] == 0) tarjan(i);

    for(int i = 1;i <= n;++i)
        cout<<(scc_color[xx[i]] != scc_color[yy[i]] ? "Safe" : "Unsafe")<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) {
        cin>>x>>y;
        xx[i] = cal(x);yy[i] = cal(y);
        tar_edge[xx[i]].push_back(yy[i]);
    }
    cin>>m;
    for(int i = n + 1;i <= n + m;++i) {
        cin>>x>>y;
        xx[i] = cal(x);yy[i] = cal(y);
        tar_edge[yy[i]].push_back(xx[i]);
    }
    work();

    return 0;
}