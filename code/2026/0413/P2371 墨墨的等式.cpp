#include<bits/stdc++.h>
using namespace std; 
#define int long long
#define N 1001000
int n,l,r,w[N],dp[N];
int cal(int dis,int x) {return (dis <= x) ? (x - dis) / w[1] + 1 : 0;}
int circle(int l,int r)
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
    for(int i = 0;i < w[1];i++) ans += cal(dp[i],r) - cal(dp[i],l - 1);
    return ans;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>l>>r;
    for(int i = 1;i <= n;++i) {
        cin>>w[i];
        if(w[i] == 0) n--,i--;
    }
    cout<<circle(l,r)<<endl;

    return 0;
}