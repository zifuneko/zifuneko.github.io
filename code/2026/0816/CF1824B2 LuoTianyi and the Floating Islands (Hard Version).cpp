#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 2000100
#define mod 1000000007
int n,k,x,y,num[N],fac[N] = {1};
vector<int> edge[N];
int qpow(int x,int y)
{
    int res = 1;
    for(;y > 0;x = (x * x) % mod,y >>= 1)
        if(y & 1) res = (res * x) % mod;
    return res;
}
void init(int m) {for(int i = 1;i <= m;++i) fac[i] = (fac[i - 1] * i) % mod;}
int C(int n,int m) {return (n < m ? 0 : fac[n] * qpow(fac[m] * fac[n - m] % mod,mod - 2) % mod);}
int dfs(int u,int pre)
{
    num[u] = 1;

    int sum = 0;
    for(auto v : edge[u])
        if(pre != v) {
            sum = (sum + dfs(v,u) + C(num[v],k / 2) * C(n - num[v],k / 2)) % mod;
            num[u] += num[v];
        }
    return sum;
}
int work()
{
    if(k % 2 == 1) return 1;
    else return (dfs(1,0) * qpow(C(n,k),mod - 2) + 1) % mod;
}
signed main()
{
    ios::sync_with_stdio(false);

    init(N - 1);

    cin>>n>>k;
    for(int i = 1;i < n;++i) {
        cin>>x>>y;
        edge[x].push_back(y);
        edge[y].push_back(x);
    }
    cout<<work()<<endl;
    
    return 0;
}