#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 401000
int n,m,k,x,cnt,fa[N],val[N],dpr[N],dpb[N],ans;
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
void dfs(int u)
{
    for(auto v : edge[u]) {
        dfs(v);
        dpr[u] += dpr[v];
        dpb[u] += dpb[v];
    }

    int minn = min(dpr[u],dpb[u]);
    ans += val[u] * minn;
    dpr[u] -= minn;
    dpb[u] -= minn;
}
signed main()
{ 
    ios::sync_with_stdio(false);

    cin>>n>>m>>k;
    for(int i = 1;i <= m;++i)
        cin>>e[i].u>>e[i].v>>e[i].w;

    kruskal_tree();

    for(int i = 1;i <= k;++i) cin>>x,dpr[x] += 1;
    for(int i = 1;i <= k;++i) cin>>x,dpb[x] += 1;

    dfs(cnt);

    cout<<ans<<endl;
    
    return 0;
}
