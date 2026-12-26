#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mod 1000000007
#define N 201
#define M 2
int t,l,r,dp[20][N][M],num[N];
int dfs(int pos,bool lim,int sum)
{
    if(pos == 0) return sum;
    else if(dp[pos][sum][lim] != -1) return dp[pos][sum][lim];

    int ans = 0,up = (lim == true ? num[pos] : 9);
    for(int x = 0;x <= up;++x) ans = (ans + dfs(pos - 1,(x == up) && lim,sum + x)) % mod;
    return dp[pos][sum][lim] = ans;
}
int work(int x)
{
    memset(dp,-1,sizeof(dp));

    int len = 0;
    while(x > 0) num[++len] = x % 10,x /= 10;
    return dfs(len,true,0) % mod;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>t;
    while(t--) {
        cin>>l>>r;
        cout<<(work(r) - work(l - 1) + mod) % mod<<endl;
    }

    return 0;
}