#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 201000
int n,m,cnt,fa[N],val[N],ans[N],sum[N];
struct Edge {int u,v,w;} e[N];
int cmp(Edge a,Edge b) {return a.w > b.w;}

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
            sum[cnt] = sum[x] + sum[y];
            int x_to_y = min(e[i].w - sum[x],ans[y] - sum[x]);
            int y_to_x = min(e[i].w - sum[y],ans[x] - sum[y]);
            ans[cnt] = max(x_to_y,y_to_x);
        }
}  
int work()
{
    for(int i = 1;i <= n;++i) sum[i] = val[i],ans[i] = 1e15;

    kruskal_tree();

    return (ans[cnt] > 0 ? ans[cnt] : -1);
}
signed main() 
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= m;++i)    
        cin>>e[i].u>>e[i].v>>e[i].w;

    cout<<work()<<endl;
    
    return 0;
}