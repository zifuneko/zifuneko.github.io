#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 301000
#define M 40
int n,m,q,x,y,cnt,fa[N],val[N],dep[N],f[N][M];
vector<int> edge[N];
struct Edge {int u,v,w;} e[N];
int cmp(Edge a,Edge b) {return a.w < b.w;}

int find(int x) {return (x == fa[x]) ? x : (fa[x] = find(fa[x]));}

void kruskal_tree() 
{
    for(int i = 1;i <= 2 * n - 1;++i) fa[i] = i;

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
void dfs(int u,int pre)
{
    f[u][0] = pre;
    dep[u] = dep[pre] + 1;

    for(int i = 1;i <= 30;++i) f[u][i] = f[f[u][i - 1]][i - 1];

    for(auto v : edge[u]) 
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
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i)
        cin>>e[i].u>>e[i].v>>e[i].w;

    kruskal_tree();

    for(int i = 1;i <= cnt;++i)
        if(fa[i] == i) dfs(i,0);

    cin>>q;
    while(q--) {
        cin>>x>>y;
        int lca_id = lca(x,y);
        if(lca_id > 0) cout<<val[lca_id]<<endl;
        else cout<<"impossible"<<endl;
    }
    
    return 0;
}