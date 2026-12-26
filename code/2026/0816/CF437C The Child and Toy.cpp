#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
int n,m,val[N],x[N],y[N];
int work()
{
    int ans = 0;
    for(int i = 1;i <= m;++i) ans += min(val[x[i]],val[y[i]]);
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= m;++i) cin>>x[i]>>y[i];
    cout<<work()<<endl;
    
    return 0;
}