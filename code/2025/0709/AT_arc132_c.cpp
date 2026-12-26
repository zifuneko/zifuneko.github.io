
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e6+5;
const int M = 31;
const int MOD = 998244353;
int d, n, dp[505][5005], val[N];

int solve()
{
    dp[0][0] = 1;
    for(int i=1; i<=n; i++)
        for(int j=0; j<(1ll << (2*d+1)); j++)
            if(dp[i-1][j] > 0)
                for(int k=-d; k<=d; k++)
                    if((1ll << (d+k) & j) == 0 && (val[i] == -1 || val[i] == k+i) && 1<=k+i && k+i<=n)
                        dp[i][(j+(1ll << (d+k))) >> 1] = (dp[i][(j + (1ll << (d+k))) >> 1] + dp[i-1][j]) % MOD;
    return dp[n][(1ll << d) - 1];
}

signed main()
{
    ios::sync_with_stdio(false);

    cin >> n >> d;
    for(int i=1; i<=n; i++)
        cin >> val[i];
    cout << solve() << endl;

    return 0;
}
