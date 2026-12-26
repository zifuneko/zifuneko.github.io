#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 10010
#define K 1030
#define M 2
#define mod 998244353
int n,ww,x,len,num[N],pow10[N] = {1};
char s[N];
bool vis[N][K][M][M];
pair<int,int> dp[N][K][M][M];
pair<int,int> dfs(int pos,bool lim,bool zero,int w)
{
    if(pos == 0) return {(w & ww) == ww,0};
    else if(vis[pos][w][lim][zero] == true) return dp[pos][w][lim][zero];
    else vis[pos][w][lim][zero] = true;

    int cnt = 0,ans = 0,up = (lim == true ? num[pos] : 9);
    for(int x = 0;x <= up;++x) {
        pair<int,int> tmp = dfs(pos - 1,x == up && lim,x == 0 && zero,w | ((1ll << x) * (x > 0 || zero == false)));
        ans = (ans + tmp.second + tmp.first * x * pow10[pos - 1]) % mod;
        cnt = (cnt + tmp.first) % mod;
    }
    return dp[pos][w][lim][zero] = {cnt,ans};
}
int work()
{
    for(int i = 1;i <= 10000;++i) pow10[i] = (10 * pow10[i - 1]) % mod;

    len = strlen(s + 1);
    for(int i = 1;i <= len;++i) num[i] = s[len + 1 - i] - '0';
    return dfs(len,true,true,0).second;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s + 1>>n;
    for(int i = 1;i <= n;++i) cin>>x,ww |= (1ll << x);
    cout<<work()<<endl;

    return 0;
}