#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 21
#define M 2
#define K 201
int n,len,dp[N][K][K][M][M],num[N];
int qpow(int x,int y,int mod)
{
    int res = 1;
    for(;y > 0;x = (x * x) % mod,y >>= 1)
        if(y & 1) res = (res * x) % mod;
    return res;
}
int dfs(int pos,bool lim,bool zero,int sum,int rem,int id)
{
    if(pos == 0) return sum == id && rem == 0;
    else if(dp[pos][sum][rem][lim][zero] != -1) return dp[pos][sum][rem][lim][zero];

    int ans = 0,up = (lim == true ? num[pos] : 9);
    for(int x = 0;x <= up;++x)
        ans += dfs(pos - 1,x == up && lim,x == 0 && zero,sum + x,(rem + x * qpow(10,pos - 1,id)) % id,id);
    return dp[pos][sum][rem][lim][zero] = ans;
}
int cal(int x,int id)
{
    memset(dp,-1,sizeof(dp));

    len = 0;
    while(x > 0) num[++len] = x % 10,x /= 10;
    return dfs(len,true,true,0,0,id);
}
int work()
{
    int ans = 0;
    for(int i = 1;i <= 200;++i) ans += cal(n,i);
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    cout<<work()<<endl;

    return 0;
}