
#include<bits/stdc++.h>
using namespace std;

const int N = 405;
// 考虑 dp[i][j] 表示前 i 个奶牛得到 j 个智商时所能达到的最大情商。
int n, s[N], f[N], dp[N * 1000 * 2]; //[-4e5, 4e5]
const int eps = 4e5;
int main() {
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> s[i] >> f[i];
    memset(dp, -0x3f, sizeof(dp));
    dp[eps] = 0;
    for(int i = 1; i <= n; i++) {
        if(s[i] >= 0) {
            for(int j = 2 * eps; j >= s[i]; j--)
                dp[j] = max(dp[j], dp[j - s[i]] + f[i]);
        } else {
            for(int j = 0; j <= 2 * eps + s[i]; j++)
                dp[j] = max(dp[j], dp[j - s[i]] + f[i]);
        }
    }
    int ans = 0;
    for(int i = eps; i <= eps * 2; i++) {
        if(dp[i] > 0) ans = max(ans, dp[i] + i - eps);
    } cout << ans;
    return 0;
}