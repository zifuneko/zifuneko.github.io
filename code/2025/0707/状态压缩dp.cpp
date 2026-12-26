
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e6+5;
const int M = 21;
int t, n, dp[N], dis[M][N];

int solve()
{
    for(int i=0; i < (1ll << n); i++) // 枚举状态（前驱状态 < 当前状态）
        for(int a=1, wa=1; a<=n; a++, wa<<=1) // 点编号为a，对应二进制位的值为 wa
            for(int b=1, wb=1; b<=n; b++, wb<<=1)
                if(a!=b && (wa & i) == 0 && (wb & i) == 0) // b 没出现过
                    dp[i|wa|wb] = max(dp[i|wa|wb], dp[i]+dis[a][b]);
    return *max_element(dp, dp + (1ll << n));
}

signed main()
{
    ios::sync_with_stdio(false);

    cin >> n;
    for(int i=1; i<=n; i++)
        for(int j=i+1; j<=n; j++)
            cin >> dis[i][j], dis[j][i] = dis[i][j];
    cout << solve() << endl;

    return 0;
}
