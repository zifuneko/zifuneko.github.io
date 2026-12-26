#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
int n,x,y,siz[N],sum,maxx;
vector<int> edge[N];
void dfs1(int u,int pre)
{
    siz[u] = 1;
    for(auto v : edge[u])
        if(v != pre) dfs1(v,u),siz[u] += siz[v];
    sum += siz[u];
}
void dfs2(int u,int pre)
{
    maxx = max(maxx,sum);
    for(auto v : edge[u])
        if(v != pre) {
            sum += n - 2 * siz[v];
            siz[u] = n - siz[v];
            siz[v] = n;
            dfs2(v,u);
            siz[v] = n - siz[u];
            siz[u] = n;
            sum -= n - 2 * siz[v];
        }
}
signed main() 
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }

    dfs1(1,0);
    dfs2(1,0);

    cout<<maxx<<endl;

    return 0;
}