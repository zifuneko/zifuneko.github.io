#include<bits/stdc++.h>
#define int long long
using namespace std;

// dp[i][j] 表示使用前 i 棵樱花树收集了 j 朵樱花所构成的合法方案数
const int MOD = 10086001;
const int N = 5e3 + 5;
int dp[N], q[N], s[N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n, k, ans = 0; 
    cin >> n >> k;
    for(int i = 1; i <= k; i++) cin >> s[i];
    dp[0] = q[0] = 1;
    for(int i = 1; i <= k; i++) {
        for(int j = 1; j <= n; j++) q[j] = dp[j] + q[j - 1];
        for(int j = n; j >= 0; j--)
            (dp[j] += q[j - 1] - q[j - min(s[i], j) - 1]) %= MOD;
        ans = (ans + dp[n]) % MOD;
    }

    if(accumulate(s + 1, s + k + 1, 0ll) < n) cout << "impossible";
    else cout << ans;
    return 0;
}