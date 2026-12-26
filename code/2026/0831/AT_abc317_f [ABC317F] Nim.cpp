#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 200
#define M 10
#define mod 998244353
int n,a,b,c,len,num[N],dp[N][M][M][M][M][M];
int dfs(int pos,int lim,int zero,int rema,int remb,int remc)
{
    if(pos == 0) return rema + remb + remc == 0 && zero == 0;
    else if(dp[pos][lim][zero][rema][remb][remc] != -1) return dp[pos][lim][zero][rema][remb][remc];

    int ans = 0,upa = ((lim & 1) != 0 ? num[pos] : 1),upb = ((lim & 2) != 0 ? num[pos] : 1),upc = ((lim & 4) != 0 ? num[pos] : 1);
    for(int x = 0;x <= upa;++x) 
        for(int y = 0;y <= upb;++y)
            for(int z = 0;z <= upc;++z) 
                if(x ^ y ^ z == 0) {
                    int lim_tmp = 1 * (x == upa) + 2 * (y == upb) + 4 * (z == upc);
                    int zero_tmp =  1 * (x == 0) + 2 * (y == 0) + 4 * (z == 0);
                    ans = (ans + dfs(pos - 1,lim & lim_tmp,zero & zero_tmp,(2 * rema + x) % a,(2 * remb + y) % b,(2 * remc + z) % c)) % mod;
                }
    return dp[pos][lim][zero][rema][remb][remc] = ans;
}
int work(int x)
{
    memset(dp,-1,sizeof(dp));

    len = 0;
    while(x > 0) num[++len] = x % 2,x /= 2;
    return dfs(len,7,7,0,0,0);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>a>>b>>c;
    cout<<work(n)<<endl;

    return 0;
}