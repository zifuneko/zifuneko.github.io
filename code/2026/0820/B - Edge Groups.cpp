#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define mod 998244353
int n,u,v,odd[N],sum[N],ans = 1;
vector<int> edge[N];
void dfs(int u,int pre) 
{
    odd[u] = true;
    int odd_son = 0;
    for(auto v : edge[u]) 
        if(v != pre) dfs(v,u),odd[u] ^= odd[v],odd_son += odd[v];
    odd_son += !odd[u];
    for(int i = odd_son - 1;i >= 1;i -= 2) ans = (ans * i) % mod;
};
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i < n;++i) {
        cin>>u>>v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    
    dfs(1,0);

    cout<<ans<<endl;

    return 0;
}