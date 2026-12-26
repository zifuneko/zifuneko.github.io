#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 200010
int n,m,cnt,len[N],num[N],xx[N],yy[N],ww[N];
int dfn[N],low[N],tar_index;
int scc_cnt,scc_color[N],scc_in[N],scc_num[N],scc_len[N],tar_stack[N],top;
string w[N],x[N],y[N];
vector<int> tar_edge[N],edge[N];
map<string,int> sk;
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
    for(int i = 1;i <= cnt;++i)
        if(scc_color[i] == 0) tarjan(i);

    for(auto [s,i] : sk) {
        int id = scc_color[i];
        if(scc_len[id] == 0 || num[i] < scc_num[id] || (num[i] == scc_num[id] && len[i] < scc_len[id]))
            scc_num[id] = num[i],scc_len[id] = len[i];
    }
    
    for(int i = 1;i <= m;++i) 
        if(scc_color[xx[i]] != scc_color[yy[i]]) 
            scc_in[scc_color[yy[i]]]++,edge[scc_color[xx[i]]].push_back(scc_color[yy[i]]);
}
void kahn() 
{
    queue<int> sk;
    for(int i = 1;i <= scc_cnt;++i)
        if(scc_in[i] == 0) sk.push(i);
    
    while(sk.empty() == false) {
        int u = sk.front();
        sk.pop();

        for(auto v : edge[u]) {
            if(scc_num[u] < scc_num[v] || (scc_num[u] == scc_num[v] && scc_len[u] < scc_len[v]))
                scc_num[v] = scc_num[u],scc_len[v] = scc_len[u];
            if(--scc_in[v] == 0) sk.push(v);
        }
    }
}
int cal(string &w)
{
    transform(w.begin(),w.end(),w.begin(),::tolower);

    if(sk.find(w) == sk.end()) {
        sk[w] = ++cnt;
        len[cnt] = w.length();
        num[cnt] = count(w.begin(),w.end(),'r');
    }
    return sk[w];
}
void work()
{       
    for(int i = 1;i <= m;++i) tar_edge[xx[i]].push_back(yy[i]);

    tar_get();

    kahn();

    int ans_num = 0,ans_len = 0;
    for(int i = 1;i <= n;++i) 
        ans_num += scc_num[scc_color[ww[i]]],ans_len += scc_len[scc_color[ww[i]]];
    cout<<ans_num<<" "<<ans_len<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>w[i],ww[i] = cal(w[i]);
    cin>>m;
    for(int i = 1;i <= m;++i) cin>>x[i]>>y[i],swap(x[i],y[i]),xx[i] = cal(x[i]),yy[i] = cal(y[i]);

    work();

    return 0;
}