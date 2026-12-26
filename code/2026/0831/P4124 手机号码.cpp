#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 12
int l,r,num[N],dp[N][N][N][2][2][2][2];
int dfs(int pos,int pre_1,int pre_2,bool conti,bool lim,bool have4,bool have8)
{
    if(have4 == 1 && have8 == 1) return 0;
    if(pos == 0) return conti;

    if(dp[pos][pre_1][pre_2][conti][lim][have4][have8] > 0)
        return dp[pos][pre_1][pre_2][conti][lim][have4][have8];

    int ans = 0,up = (lim == true ? num[pos] : 9);
    for(int i = 0;i <= up;i++)
        ans += dfs(pos - 1,i,pre_1,conti || (i == pre_2 && i == pre_1),lim && (i == up),have4 || (i == 4),have8 || (i == 8));
    return dp[pos][pre_1][pre_2][conti][lim][have4][have8] = ans;
}
int dig_init(int x)
{
    if(x < 1e10) return 0;
    memset(dp,0,sizeof(dp));

    int len = 0,ans = 0;
    while(x > 0) num[++len] = x % 10,x /= 10;
    for(int i = 1;i <= num[11];i++) ans += dfs(10,i,0,0,i == num[11],i == 4,i == 8);
    return ans;
}
signed main()
{
    cin>>l>>r;
    cout<<dig_init(r) - dig_init(l - 1)<<endl;

    return 0;
}