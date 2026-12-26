
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 105;
const int INF = 1e9;
// dp[i][j] 表示在 d 天内前 i 个人处理 j 个第一个项目的模块后可以处理多少个第二个软件的模块
int d1[N], d2[N], dp[N][N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n, m; cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> d1[i] >> d2[i];

    for(int d = 0; d <= 100; d++) {
        memset(dp, 0xcf, sizeof(dp));
        dp[0][0] = 0;
        for(int i = 1; i <= n; i++)
            for(int j = 0; j <= m; j++)
                for(int k = 0; k <= j; k++)
                    if(d - (j - k) * d1[i] >= 0)
                        dp[i][j] = max(dp[i][j], dp[i - 1][k] + (d - (j - k) * d1[i]) / d2[i]);
        if(dp[n][m] >= m) { cout << d; return 0; }
    }

    return 0;
}