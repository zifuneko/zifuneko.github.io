#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 51
#define M 2
int l,r,dp[N][N][N][M][M],num[N];
int dfs(int pos,bool lim,bool zero,int num0,int num1)
{
    if(pos == 0) return num0 >= num1;
    else if(dp[pos][num0][num1][lim][zero] != -1) return dp[pos][num0][num1][lim][zero];

    int ans = 0,up = (lim == true ? num[pos] : 1);
    for(int x = 0;x <= up;++x) 
        ans += dfs(pos - 1,x == up && lim,x == 0 && zero,num0 + (x == 0 && zero == false),num1 + (x == 1));
    return dp[pos][num0][num1][lim][zero] = ans;
}
int work(int x)
{
    memset(dp,-1,sizeof(dp));

    int len = 0;
    while(x > 0) num[++len] = x % 2,x /= 2;
    return dfs(len,true,true,0,0);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>l>>r;
    cout<<work(r) - work(l - 1)<<endl;

    return 0;
}