#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1010
int n,cnt,prime[N],dp[N] = {1};
bool isprime[N];
void sieve(int m)
{
    for(int i = 2;i <= m;++i) isprime[i] = true;
    for(int i = 2;i <= m;++i)
        if(isprime[i] == true) {
            prime[++cnt] = i;
            for(int j = 2;i * j <= m;++j) isprime[i * j] = false;
        }
}
int work()
{
    sieve(n);

    for(int i = 1;i <= cnt;++i)
        for(int j = n;j >= prime[i];--j)
            for(int k = prime[i];k <= j;k *= prime[i]) dp[j] += dp[j - k];

    int ans = 1;
    for(int i = 1;i <= n;++i) ans += dp[i];
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    cout<<work()<<endl;

    return 0;
}