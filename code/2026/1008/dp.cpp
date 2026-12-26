#include<bits/stdc++.h>
using namespace std;

const int N = 305;
// p[i][j][k] 表示在 [i, j] 里面还剩个 k 可以吃的最大体重
// dp[i][j] 表示 [i, j] 吃完可以得到最大的体重
int p[N][N][N], dp[N][N], w[N], l[N], r[N];
signed main() {
    int n, m; cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        cin >> w[i] >> l[i] >> r[i];
        for(int j = l[i]; j <= r[i]; j++)
            p[l[i]][r[i]][j] = w[i];
    }
    for(int k = 1; k <= n; k++) 
        for(int i = k; i >= 1; i--)
            for(int j = k; j <= n; j++)
                p[i - 1][j][k] = max(p[i][j][k], p[i - 1][j][k]),
                p[i][j + 1][k] = max(p[i][j][k], p[i][j + 1][k]);        
    for(int len = 1; len <= n; len++)
        for(int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            for(int k = i; k < j; k++)
                dp[i][j] = max(dp[i][j], dp[i][k] + dp[k + 1][j]);
            for(int k = i; k <= j; k++) 
                dp[i][j] = max(dp[i][j], (k != i ? dp[i][k - 1] : 0) + (k != j ? dp[k + 1][j] : 0) + p[i][j][k]);
        }
    cout << dp[1][n];
    return 0;
}