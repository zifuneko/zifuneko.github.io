#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200010
#define mod 998244353;
int n,ans,val[N],dp[4][8];
int work()
{
    for(int i = 1;i <= n;++i)
        if(val[i] % 2 == 1) {
            (dp[3][3] += dp[2][1] + dp[3][5]) %= mod;
            (dp[3][5] += dp[2][2] + dp[3][6]) %= mod;
            (dp[2][1] += dp[1][0]) %= mod;
            (dp[2][3] += dp[1][1]) %= mod;
            (dp[1][1] += 1) %= mod;
        }
        else {
            (dp[3][6] += dp[2][3] + dp[3][3]) %= mod;
            (dp[3][0] += dp[2][0] + dp[3][0]) %= mod;
            (dp[2][2] += dp[1][1]) %= mod;
            (dp[2][0] += dp[1][0]) %= mod;
            (dp[1][0] += 1) %= mod;
        }
    return (dp[3][0] + dp[3][3] + dp[3][5] + dp[3][6]) % mod;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cout<<work()<<endl;

    return 0;
}