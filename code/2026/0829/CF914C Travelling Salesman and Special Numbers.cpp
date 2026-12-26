#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1010
#define mod 1000000007
int k,len,val[N],sum[N],num[N],dp[N][N][2];
char s[N];
void init()
{
    memset(dp,-1,sizeof(dp));
    for(int i = 1;i <= 1000;++i) sum[i] = sum[i ^ (i & (-i))] + 1;
    for(int i = 2;i <= 1000;++i) num[i] = num[sum[i]] + 1;
    len = strlen(s);
    for(int i = 1;i <= len;++i) val[i] = s[len - i] - '0';
}
int dfs(int pos,int cnt,int lim)
{
    if(pos == 0) return (num[cnt] + 1 == k) * (cnt > 0);
    else if(dp[pos][cnt][lim] != -1) return dp[pos][cnt][lim];
    else if(lim == false) return dp[pos][cnt][lim] = (dfs(pos - 1,cnt,false) + dfs(pos - 1,cnt + 1,false)) % mod;
    else if(val[pos] == 0) return dp[pos][cnt][lim] = dfs(pos - 1,cnt,true);
    else return dp[pos][cnt][lim] = (dfs(pos - 1,cnt,false) + dfs(pos - 1,cnt + 1,true)) % mod;
}
int work()
{
    init();

    if(k == 0) return 1;
    else return dfs(len,0,true) - (k == 1);
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s>>k;
    cout<<work()<<endl;
    
    return 0;
}