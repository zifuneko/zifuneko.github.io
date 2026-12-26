#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 201000
#define M 31
int n,m,q,x,k,cnt,sum[N],f[N][M],fa[N],val[N];
vector<int> edge[N];
struct Edge {int u,v,w;} e[N];
int cmp(Edge a,Edge b) {return a.w > b.w;}
int find(int x) {return (x == fa[x]) ? x : (fa[x] = find(fa[x]));}
void dfs(int u,int pre)
{
    f[u][0] = pre;
    sum[u] = (u <= n);

    for(int i = 1;i <= 30;++i) f[u][i] = f[f[u][i - 1]][i - 1];

    for(auto v : edge[u]) 
        if(v != pre) dfs(v,u),sum[u] += sum[v];
}
int cal(int x,int w)
{
    for(int i = 30;i >= 0;--i)
        if(f[x][i] > 0 && val[f[x][i]] >= w) x = f[x][i];
    return val[x] >= w ? sum[x] - 1 : 0;
}
void kruskal_tree() 
{
    for(int i = 1;i <= 2 * n - 1;++i) fa[i] = i,val[i] = 1e9;

    sort(e + 1,e + 1 + m,cmp);

    cnt = n;
    for(int i = 1;i <= m && cnt < 2 * n - 1;++i)
        if(find(e[i].u) != find(e[i].v)) {
            int x = find(e[i].u),y = find(e[i].v);
            fa[x] = fa[y] = ++cnt;
            val[cnt] = e[i].w;
            edge[cnt].push_back(x);
            edge[cnt].push_back(y);
        }
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>q;
    m = n - 1;
    for(int i = 1;i <= m;++i) cin>>e[i].u>>e[i].v>>e[i].w;

    kruskal_tree();

    dfs(2 * n - 1,0);

    while(q--) cin>>k>>x,cout<<cal(x,k)<<endl;
    
    return 0;
}

