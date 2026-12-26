#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 21
int l,r,dp[N][N][2][2],num[N];
int dfs(int pos,bool lim,bool zero,int sum,int dig)
{
    if(pos == 0) return sum;
    else if(dp[pos][sum][lim][zero] != -1) return dp[pos][sum][lim][zero];

    int ans = 0,up = (lim == true ? num[pos] : 9);
    for(int x = 0;x <= up;++x) ans += dfs(pos - 1,x == up && lim,x == 0 && zero,sum + (x == dig) * (x > 0 || zero == false),dig);
    return dp[pos][sum][lim][zero] = ans;
}
int work(int x,int d)
{
    memset(dp,-1,sizeof(dp));

    int len = 0;
    while(x > 0) num[++len] = x % 10,x /= 10;
    return dfs(len,true,true,0,d);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>l>>r;
    for(int i = 0;i <= 9;++i) cout<<work(r,i) - work(l - 1,i)<<" ";
    cout<<endl;

    return 0;
}