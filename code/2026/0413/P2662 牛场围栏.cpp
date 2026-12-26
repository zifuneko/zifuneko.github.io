#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int n,m,cnt,x,w[N],dp[N];
bool vis[N];
int cal(int dis,int x) {return (dis <= x) ? (x - dis) / w[1] + 1 : 0;}
int circle()
{
    sort(w + 1,w + n + 1);
    sort(w + 2,w + n + 1,greater<int>());
    for(int i = 1;i < w[1];++i) dp[i] = 2e18;
    dp[0] = 0;

    for(int i = 2;i <= n;++i)
        for(int st = 0,up = __gcd(w[i],w[1]) - 1;st <= up;++st)
            for(int u = st,c = 0;c < 2;c += (u == st)) {
                int v = (u + w[i]) % w[1];
                dp[v] = min(dp[v],dp[u] + w[i]);
                u = v;
            }

    int ans = 0;
    for(int i = 1;i < w[1];i++) ans = max(ans,dp[i] - w[1]);
    return (ans == 0 ? -1 : ans);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>cnt>>m;
    for(int i = 1;i <= cnt;++i) {
        cin>>x;
        for(int i = max(0ll,x - m);i <= x;++i) vis[i] = true;
    }

    for(int i = 1;i <= 3000;++i) 
        if(vis[i] == true) w[++n] = i;

    cout<<circle()<<endl;

    return 0;
}