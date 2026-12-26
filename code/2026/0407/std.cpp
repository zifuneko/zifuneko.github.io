#include <bits/stdc++.h>
using namespace std;

const int MAXG = 105;
const int MAXH = 2505;

int t[MAXG], f[MAXG], h[MAXG];
int dp[MAXG][MAXH];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int D, G;
    cin >> D >> G;

    for (int i = 1; i <= G; i++) {
        cin >> t[i] >> f[i] >> h[i];
    }

    memset(dp, -1, sizeof(dp));
    dp[0][0] = 10;

    for (int i = 1; i <= G; i++) {
        for (int j = 0; j < MAXH; j++) {

            // 不选
            dp[i][j] = dp[i-1][j];

            // 吃（来源：j）
            if (dp[i-1][j] >= t[i]) {
                dp[i][j] = max(dp[i][j], dp[i-1][j] + f[i]);
            }

            // 堆（来源：j - h[i]）
            if (j >= h[i] && dp[i-1][j - h[i]] >= t[i]) {
                dp[i][j] = max(dp[i][j], dp[i-1][j - h[i]]);
            }
        }

        // 判断是否逃出
        for (int j = D; j < MAXH; j++) {
            if (dp[i][j] >= 0) {
                cout << t[i] << '\n';
                return 0;
            }
        }
    }

    // 不能逃，输出最长存活时间
    int ans = 0;
    for (int j = 0; j < MAXH; j++) {
        ans = max(ans, dp[G][j]);
    }

    cout << ans << '\n';
}