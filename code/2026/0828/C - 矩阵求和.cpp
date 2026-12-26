#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 10000010
#define mod 1000000007
int n,f[N];
int work() 
{
    int ans = 0;
    for(int i = n;i >= 1;--i) {
        f[i] = (n / i) * (n / i) % mod;
        for(int j = i * 2;j <= n;j += i) (f[i] -= f[j]) %= mod;
        (ans += (i * i) % mod * f[i]) %= mod;
    }
    return (ans + mod) % mod;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    cout<<work()<<endl;

    return 0;
}