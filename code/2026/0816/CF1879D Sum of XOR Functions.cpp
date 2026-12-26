#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000010
#define mod 998244353
int n,val[N];
int cal(int x)
{
    int ans = 0,num0 = 1,num1 = 0,sum0 = 0,sum1 = 0,w = 0;
    for(int i = 1;i <= n;++i) {
        w += ((val[i] & x) > 0);
        if(w % 2 == 1) ans = (ans + num0 * i - sum0) % mod,num1++,sum1 += i;
        else ans = (ans + num1 * i - sum1) % mod,num0++,sum0 += i;
    }
    return ans;
}
int work()
{
    int ans = 0;
    for(int i = 0;i <= 30;++i) ans = (ans + (1ll << i) * cal(1ll << i)) % mod;
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n;
    for(int i = 1;i <= n;++i) cin>>val[i];
    cout<<work()<<endl;

    return 0;
}