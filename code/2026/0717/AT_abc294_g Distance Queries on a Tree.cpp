#include<bits/stdc++.h>
using namespace std;
#define int long long
#define lowbit(x) (x & -x)
#define N 200050
int n,q,op,x,y,id,in[N],out[N],f[N][21],dep[N] = {0,1};
vector<int> edge[N];
struct Edge {int u,v,w;} e[N];
void dfs(int u,int fa)
{
    f[u][0] = fa;
    for(int i = 1;i <= 20;++i) f[u][i] = f[f[u][i - 1]][i - 1];

    in[u] = ++id;
    for(auto v : edge[u]) if(v != fa) dep[v] = dep[u] + 1,dfs(v,u);
    out[u] = ++id;
}
int LCA(int x, int y)
{
    if(dep[x] > dep[y]) swap(x,y);
    for(int i = 20;i >= 0;--i) if(dep[f[y][i]] >= dep[x]) y = f[y][i];
    if(x == y) return x;
    for(int i = 20;i >= 0;--i) if(f[y][i] != f[x][i]) y = f[y][i],x = f[x][i];
    return f[x][0];
}
struct BIT
{
    int M;
    vector<int> node;
    BIT(int x): M(x) {node.assign(M + 1,0);}
    void upd(int pos,int k) {for(int i = pos;i <= M;i += lowbit(i)) node[i] += k;}
    int qry(int pos) {
        int res = 0;
        for(int i = pos;i > 0;i -= lowbit(i)) res += node[i];
        return res;
    }
} sk(N << 1);
signed main() 
{
    ios::sync_with_stdio(false); 

    cin>>n;
    for(int i = 1;i < n;++i) { 
        cin>>e[i].u>>e[i].v>>e[i].w;
        edge[e[i].u].push_back(e[i].v);
        edge[e[i].v].push_back(e[i].u);
    }

    dfs(1,0);

    for(int i = 1;i < n;++i) {
        if(in[e[i].v] > in[e[i].u]) swap(e[i].v,e[i].u);
        sk.upd(in[e[i].u],e[i].w);
        sk.upd(out[e[i].u],-e[i].w);    
    }

    cin>>q;
    while(q--) {
        cin>>op>>x>>y;
        if(op == 1) {
            sk.upd(in[e[x].u],y - e[x].w);
            sk.upd(out[e[x].u],e[x].w - y);
            e[x].w = y;
        }
        else cout<<sk.qry(in[x]) + sk.qry(in[y]) - 2 * sk.qry(in[LCA(x,y)])<<endl;
    }

    return 0;
}