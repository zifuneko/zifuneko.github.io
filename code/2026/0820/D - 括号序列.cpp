#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 5010
#define mod 1000000007
int ans,dp[N][N],num[N],sum[N];
string s;
int cal(string s)
{
    memset(num,0,sizeof(num));
    memset(dp,0,sizeof(dp));
    
    int lcnt = 0,rcnt = 0,cnt = 0;
    for(int i = 0;i < s.length();++i)
        if(s[i] == '(') lcnt++;
        else {
            rcnt++;
            if(lcnt != 0) rcnt--,lcnt--;
            num[++cnt] = rcnt;
        }

    dp[0][0] = 1;
    sum[0] = 1;
    for(int i = 1;i <= cnt;++i) {
        for(int j = 1;j <= cnt;++j) (sum[j] = sum[j - 1] + dp[i - 1][j]) %= mod;
        for(int j = num[i];j <= cnt;++j) (dp[i][j] += (sum[j] - sum[num[i - 1] - 1])) %= mod;
    }
    return (dp[cnt][num[cnt]] + mod) % mod;
}
string rev(string s)
{
    string w;
    for(int i = s.length() - 1;i >= 0;--i) w += '(' + ')' - s[i];
    return w;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>s;
    cout<<(cal(s) * cal(rev(s))) % mod<<endl;

    return 0;
}