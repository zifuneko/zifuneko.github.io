#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 100010
int n,x,y,k,ans[N],val[N],f[N][31];
vector<int> edge[N];
void dfs1(int u,int pre)
{
    f[u][0] = val[u];
    for(auto v : edge[u])
        if(v != pre) {
            dfs1(v,u);
            for(int i = 1;i <= k;++i) f[u][i] += f[v][i - 1];
        }
}
void dfs2(int u,int pre)
{
    for(auto v : edge[u])
        if(v != pre) {
            for(int j = k;j >= 2;--j) f[v][j] -= f[v][j - 2];
            for(int j = 1;j <= k;++j) f[v][j] += f[u][j - 1];
            dfs2(v,u);
        }
}
void work()
{
    dfs1(1,0);
    dfs2(1,0);

    for(int i = 1;i <= n;++i)
        for(int j = 0;j <= k;++j) ans[i] += f[i][j];
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>k;
    for(int i = 1;i < n;++i) {
        cin>>x>>y; 
        edge[x].push_back(y); 
        edge[y].push_back(x); 
    }
    for(int i = 1;i <= n;++i) cin>>val[i];
    
    work();

    for(int i = 1;i <= n;++i) cout<<ans[i]<<endl;

    return 0;
}