#include<bits/stdc++.h>
using namespace std;
#define N 500010
#define M 30
int n,q,x,y,k,siz[N],dep[N],son[N],lpos[N << 1],rpos[N << 1],id[N << 1],sum[N],dfn;
bool odd[N][M],ans[N];
char s[N];
vector<int> edge[N];
vector<pair<int,int>> qry[N];
void dfs1(int u,int pre)
{
    lpos[u] = ++dfn;
    id[dfn] = u;
    siz[u] = 1;
    dep[u] = dep[pre] + 1;
    for(auto v : edge[u])
        if(v != pre) {
            dfs1(v,u);
            siz[u] += siz[v];
            if(siz[v] > siz[son[u]]) son[u] = v;
        }
    rpos[u] = dfn;
}
void change(int x) 
{
    int w = s[x] - 'a' + 1;
    (odd[dep[x]][w] == false) ? sum[dep[x]]++ : sum[dep[x]]--;
    odd[dep[x]][w] = !odd[dep[x]][w];
}
void dfs2(int u,int pre,bool keep)
{
    for(auto v : edge[u])
        if(v != son[u] && v != pre) dfs2(v,u,false);
    if(son[u] > 0) dfs2(son[u],u,true);

    change(u);

    for(auto v : edge[u])
        if(v != son[u] && v != pre)
            for(int i = lpos[v];i <= rpos[v];++i) change(id[i]);

    for(auto [k,idx] : qry[u]) ans[idx] = (sum[k] <= 1);

    if(keep == false)
        for(int i = lpos[u];i <= rpos[u];++i) change(id[i]);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    for(int i = 2;i <= n;++i) {
        cin>>x;
        edge[i].push_back(x);
        edge[x].push_back(i);
    }
    cin>>s + 1;
    for(int i = 1;i <= q;++i) {
        cin>>x>>k;
        qry[x].push_back({k,i});
    }

    dfs1(1,0);
    dfs2(1,0,true);

    for(int i = 1;i <= q;++i) cout<<(ans[i] == true ? "Yes" : "No")<<'\n';

    return 0;
}