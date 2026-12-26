#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000100
#define M 21
int t,n,q,l,r,maxx,f[N][M];
void init()
{
    for(int i = 1;i <= maxx;++i) f[i][0] = max(f[i][0],f[i - 1][0]);
    for(int i = 1;i <= 20;++i)
        for(int j = 0;j <= maxx;++j) f[j][i] = f[f[j][i - 1]][i - 1];
}
int work()
{
    int ans = 0;
    for(int i = 20;i >= 0;--i)
        if(f[l][i] < r) ans += 1ll << i,l = f[l][i];
    return (f[l][0] >= r ? ans + 1 : - 1);
}
signed main()
{
    ios::sync_with_stdio(false);
    
    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>l>>r,f[l][0] = max(f[l][0],r),maxx = max(maxx,r);

    init();

    while(q--) cin>>l>>r,cout<<work()<<endl;
    
    return 0;
}