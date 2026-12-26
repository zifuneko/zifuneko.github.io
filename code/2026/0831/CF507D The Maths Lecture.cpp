#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1010
int n,k,mod,dp[N][N][2],w[N] = {1};
int dfs(int pos,int rem,bool sta)
{
    if(pos == n + 1) return sta;
    else if(dp[pos][rem][sta] != -1) return dp[pos][rem][sta];

    int ans = 0;
    for(int i = (pos == n);i <= 9;++i) {
        int res = (rem + i * w[pos - 1]) % k;
        ans = (ans + dfs(pos + 1,res,sta || (res == 0 && (rem > 0 || i > 0)))) % mod;
    }
    return dp[pos][rem][sta] = ans;
}
int work()
{
    memset(dp,-1,sizeof(dp));
    for(int i = 1;i <= n;++i) w[i] = (10 * w[i - 1]) % k;
    return dfs(1,0,false);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>k>>mod;
    cout<<work()<<endl;

    return 0;
}