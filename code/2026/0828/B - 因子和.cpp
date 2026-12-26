#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mod 9901
int a,b;
int qpow(int x,int y)
{
    int res = 1;
    for(;y > 0;x = (x * x) % mod,y >>= 1)
        if(y & 1) res = (res * x) % mod;
    return res;
}
int work()
{
    int ans = 1;
    for(int i = 2;i <= a;++i)
        if(a % i == 0) {
            int cnt = 0;
            while(a % i == 0) cnt++,a /= i; 
            if((i - 1) % mod == 0) (ans *= cnt * b + 1) %= mod;
            else (ans *= (qpow(i,cnt * b + 1) - 1) * qpow(i - 1,mod - 2) % mod) %= mod;
        }
    return (ans + mod) % mod;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>a>>b;
    cout<<work()<<endl;

    return 0;
}