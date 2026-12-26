#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 20010
#define M 21
int n,q,x,y,val[N];
struct Basis 
{
    vector<int> basis;
    void add(int w) {
        for(auto x : basis) w = min(w,w ^ x);
        for(auto &x : basis) x = min(x,x ^ w);
        if(w > 0) basis.push_back(w);
    }
    void merge(Basis a) {
        for(auto x : a.basis) add(x);
    }
    int cal_max() {
        int ans = 0;
        for(auto x : basis)
            if((ans ^ x) > ans) ans ^= x;
        return ans;
    }
};
struct LCA
{
    int dep[N],f[N][M];
    Basis sum[N][M];
    vector<int> edge[N];
    void init(int u,int pre) {
        f[u][0] = pre;
        sum[u][0].add(val[u]);
        dep[u] = dep[pre] + 1;

        for(int i = 1;i <= 20;++i) {
            f[u][i] = f[f[u][i - 1]][i - 1];
            sum[u][i] = sum[u][i - 1];
            sum[u][i].merge(sum[f[u][i - 1]][i - 1]);
        }

        for(auto v : edge[u]) 
            if(v != pre) init(v,u);
    }
    int lca(int x,int y) {
        if(dep[x] > dep[y]) swap(x,y);
        for(int i = 20;i >= 0;--i)
            if(dep[f[y][i]] >= dep[x]) y = f[y][i];
        if(y == x) return x;

        for(int i = 20;i >= 0;--i)
            if(f[y][i] != f[x][i]) y = f[y][i],x = f[x][i];
        return f[x][0];
    }
    Basis get_bas(int u,int id) {
        Basis res;
        for(int i = 20;i >= 0;--i)
            if(dep[f[u][i]] >= dep[id]) res.merge(sum[u][i]),u = f[u][i];
        return res;
    }
    Basis qry_bas(int a,int b) {
        int c = lca(a,b);
        Basis res = get_bas(a,c);
        res.merge(get_bas(b,c));
        res.add(val[c]);
        return res;
    }
} sk;
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        sk.edge[x].push_back(y);
        sk.edge[y].push_back(x);
    }

    sk.init(1,0);

    while(q--) {
        cin>>x>>y;
        cout<<sk.qry_bas(x,y).cal_max()<<endl;
    }
    
    return 0;
}
