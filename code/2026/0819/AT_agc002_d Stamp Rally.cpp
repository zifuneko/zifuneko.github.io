#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 201000
int n,m,q,x,y,z,cnt,fa[N],val[N],f[N][31],dp[N];
vector<int> edge[N];
struct Edge {int u,v,w;} e[N];
int cmp(Edge a,Edge b) {return a.w < b.w;}

int find(int x) {return (x == fa[x]) ? x : (fa[x] = find(fa[x]));}

void dfs(int u,int pre)
{
    f[u][0] = pre;

    for(int i = 1;i <= 30;++i) f[u][i] = f[f[u][i - 1]][i - 1];

    for(auto v : edge[u]) dfs(v,u),dp[u] += dp[v];
}
bool judge(int lim,int x,int y,int z)
{
    for(int i = 30;i >= 0;--i) {
        if(val[f[x][i]] <= lim) x = f[x][i];
        if(val[f[y][i]] <= lim) y = f[y][i];
    }

    return (x == y ? (dp[x] >= z) : (dp[x] + dp[y] >= z));
}
int binary_search_min(int left,int right,int x,int y,int z)
{
    while(left <= right) {
        int mid = left + (right - left) / 2;
        if(judge(mid,x,y,z) == true) right = mid - 1;
        else left = mid + 1;
    }
    return left;
}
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

void work()
{
    for(int i = 1;i <= n;++i) dp[i] = 1;
    val[0] = 1e15;

    kruskal_tree();

    dfs(cnt,0);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= m;++i)
        cin>>e[i].u>>e[i].v,e[i].w = i;

    work();

    cin>>q;
    while(q--) {
        cin>>x>>y>>z;
        cout<<binary_search_min(0,cnt,x,y,z)<<endl;
    }
    
    return 0;
}