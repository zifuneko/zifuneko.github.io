#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 201
#define K 1100
#define M 2
int t,b,l,r,dp[11][N][K][M],num[N];
int dfs(int pos,bool lim,bool zero,int sta,int d)
{
    if(pos == 0) return sta == 0;
    else if(lim == false && dp[d][pos][sta][zero] != -1) return dp[d][pos][sta][zero];

    int ans = 0,up = (lim == true ? num[pos] : b - 1);
    for(int x = 0;x <= up;++x) {
        if(zero == false || x > 0) ans += dfs(pos - 1,(x == up) && lim,zero && x == 0,sta ^ (1ll << x),d);
        else ans += dfs(pos - 1,(x == up) && lim,zero && x == 0,sta,d);
    }

    if(lim == false) return dp[d][pos][sta][zero] = ans;
    else return ans;
}
int work(int x)
{
    int len = 0;
    while(x > 0) num[++len] = x % b,x /= b;
    return dfs(len,true,true,0,b);
}
signed main()
{
    ios::sync_with_stdio(false);
    
    memset(dp,-1,sizeof(dp));
    
    cin>>t;
    while(t--) {
        cin>>b>>l>>r;
        cout<<work(r) - work(l - 1)<<endl;
    }

    return 0;
}