
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e3 + 5;
const int INF = 1e9;
// dp[i][j][0/1] 表示套完 [i, j] 中的所有牛后最后在左0（右1）端点的最小损失
int a[N], dp[N][N][2];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i]; 
    a[++n] = 0;
    sort(a + 1, a + n + 1);
    int s = lower_bound(a + 1, a + n + 1, 0) - a;
    memset(dp, 0x3f, sizeof dp);
    dp[s][s][0] = dp[s][s][1] = 0;
    for(int len = 2; len <= n; len++) 
        for(int i = 1; i <= n - len + 1; i++) {
            int j = i + len - 1;
            int remain = n - (j - i);
            dp[i][j][0] = min(dp[i + 1][j][0] + abs(a[i] - a[i + 1]) * remain,
                              dp[i + 1][j][1] + abs(a[i] - a[j]) * remain);
            dp[i][j][1] = min(dp[i][j - 1][0] + abs(a[j] - a[i]) * remain,
                              dp[i][j - 1][1] + abs(a[j] - a[j - 1]) * remain);
        }
    cout << min(dp[1][n][0], dp[1][n][1]);
    
    return 0;
}