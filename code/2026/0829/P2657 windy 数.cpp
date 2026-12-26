#include<bits/stdc++.h>
using namespace std;
#define N 21
#define M 2
int l,r,len,dp[N][N][M][M],num[N];
int dfs(int pos,bool lim,bool zero,int pre)
{
    if(pos == 0) return 1;
    else if(dp[pos][pre][lim][zero] != -1) return dp[pos][pre][lim][zero];

    int ans = 0,up = (lim == true ? num[pos] : 9);
    for(int x = 0;x <= up;++x) 
        if(abs(x - pre) >= 2 || zero == true) 
            ans += dfs(pos - 1,x == up && lim,x == 0 && zero,x);
    return dp[pos][pre][lim][zero] = ans;
}
int work(int x)
{
    memset(dp,-1,sizeof(dp));

    len = 0;
    while(x > 0) num[++len] = x % 10,x /= 10;
    return dfs(len,true,true,0);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>l>>r;
    cout<<work(r) - work(l - 1)<<endl;

    return 0;
}