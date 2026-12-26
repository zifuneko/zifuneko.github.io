#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
#define mod 1000000007
int n,m,dp[N];
int work()
{
    if(n == 1) return 1;

    dp[n - 1] = 1;
    for(int i = n - 2;i >= 1;--i) {
        dp[i] = 1;
        for(int j = 1;i * j <= n;++j) {
            if(i * j - 1 > i) (dp[i] += dp[i * j - 1]) %= mod;
            if(i * j > i && i * j + 1 <= n && i > 1) (dp[i] += dp[i * j]) %= mod;
            if(i * j + 1 > i && i * j + 2 <= n && i > 2) (dp[i] += dp[i * j + 1]) %= mod;
        }
    
    return (dp[1] * n) % mod;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    cout<<work()<<endl;

    return 0;
}