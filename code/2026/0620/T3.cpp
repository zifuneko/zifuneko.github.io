
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e6 + 5;
const int MOD = 1e9 + 7;
// dp[i][j] 表示长度为 i 的合法序列，并后一个数为 j 的方案数。
signed main()
{
    freopen("ap.in", "r", stdin);
    freopen("ap.out", "w", stdout);
    ios::sync_with_stdio(false);
    int n, k, d1, d2;
    cin >> n >> k >> d1 >> d2;
    vector<int> dp(k + 1, 1), tdp(k + 1);
    vector<int> q(k + 1);
    for(int i = 2; i <= n; i++) {
        q[0] = 0;
        for(int j = 1; j <= k; j++) 
            q[j] = (q[j - 1] + dp[j]) % MOD;
        fill(tdp.begin(), tdp.end(), 0);
        for(int j = 1; j <= k; j++) {
            int l = max(1ll, j - d2);
            int r = j - d1;
            if(r < 1 || l > r) continue;
            else tdp[j] = (q[r] - q[l - 1] + MOD) % MOD;
        }
        dp.swap(tdp);
    }
    int ans = 0;
    for(int j = 1; j <= k; j++) ans = (ans + dp[j]) % MOD;
    cout << ans;
    return 0;
}