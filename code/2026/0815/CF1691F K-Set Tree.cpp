#include <bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
#define mod 1000000007
int n,k,x,y,sum,ans,siz[N],fac[N] = {1},inv[N];
vector<int> edge[N];
int qpow(int x,int y)
{
    int res = 1;
    for(;y > 0;x = (x * x) % mod,y >>= 1)
        if(y & 1) res = (res * x) % mod;
    return res;
}
void init(int m)
{
    for(int i = 1;i <= m;++i) fac[i] = (fac[i - 1] * i) % mod;
    inv[m] = qpow(fac[m],mod - 2);
    for(int i = m;i >= 1;--i) inv[i - 1] = (inv[i] * i) % mod;
}
int C(int n,int m) 
{
    if(m > n) return 0;
    else return ((fac[n] * inv[m]) % mod * inv[n - m]) % mod;
}
void dfs1(int u,int pre)
{
    siz[u] = 1;
    for(auto v : edge[u])
        if(v != pre) dfs1(v,u),siz[u] += siz[v];
    for(auto v : edge[u])
        if(v != pre) sum = (sum - (siz[u] - siz[v]) * C(siz[v],k)) % mod;
}
void dfs2(int u,int pre,int w)
{
    int tmp = 0;
    for(auto v : edge[u]) tmp = (tmp + C(siz[v],k)) % mod;
    w = (w - siz[pre] * (tmp - C(siz[pre],k)) - (n - siz[pre]) * C(siz[pre],k)) % mod;

    ans = (ans + w) % mod;

    for(auto v : edge[u])
        if(v != pre) {
            int tmpw = (w + siz[v] * (tmp - C(siz[v],k)) + (n - siz[v]) * C(siz[v],k)) % mod;
            siz[u] = n - siz[v];
            siz[v] = n;
            dfs2(v,u,tmpw);
            siz[v] = n - siz[u];
            siz[u] = n;
        }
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

    init(n);

    dfs1(1,0);

    dfs2(1,0,sum + n * C(n,k));

    cout<<(ans + mod) % mod<<endl;

    return 0;
}