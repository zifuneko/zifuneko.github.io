#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200100
int n,val[N];
int work()
{
    int ans = 0;
    for(int i = 1;i <= n;++i) ans += val[i] * (n - val[i] + 1);
    for(int i = 2;i <= n;++i) ans -= min(val[i - 1],val[i]) * (n - max(val[i - 1],val[i]) + 1);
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