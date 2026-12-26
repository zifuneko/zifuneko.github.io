#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 201000
#define M 40
int t,n,m,q,l,r,cnt,fa[N],val[N],dep[N],f[N][M],st[N][M];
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

    for(auto v : edge[u]) dfs(v,u);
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
void ST_ini(int n)
{
    for(int i = 1;i <= n;++i) st[i][0] = val[lca(i,i + 1)];
    
    for(int len = 1;(1ll << len) <= n;++len)
        for(int l = 1;l + (1ll << len) - 1 <= n;++l)
            st[l][len] = max(st[l][len - 1],st[l + (1ll << (len - 1))][len - 1]);
}

int ST_q(int l,int r)
{
    if(l > r) return 0;
    int k = log(r - l + 1) / log(2.0);
    return max(st[l][k],st[r - (1ll << k) + 1][k]);
}
void work()
{
    kruskal_tree();

    dfs(cnt,0);

    ST_ini(n - 1);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>n>>m>>q;
        for(int i = 1;i <= m;++i)
            cin>>e[i].u>>e[i].v,e[i].w = i;

        work();
        
        while(q--) cin>>l>>r,cout<<ST_q(l,r - 1)<<" ";
        cout<<endl;

        for(int i = 1;i <= cnt;++i) edge[i].clear();
    }

    return 0;
}