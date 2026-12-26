#include<bits/stdc++.h>
#define int long long
using namespace std;

// dp[i] 以 i 结尾得到合法子序列数量
const int N = 4e5 + 5;
const int MOD = 1e9 + 7;
int n, a[N], vis[N], dp[N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    reverse(a + 1, a + n + 1);
    for(int i = 1; i <= n; i++) dp[i] = 1;
    for(int i = 1; i <= n; i++) {
        int x = a[i];
        for(int mask = x & (x - 1); mask; mask = x & (mask - 1))
            if(vis[mask]) dp[x] = (dp[x] + dp[mask]) % MOD;
        vis[x] = 1;
    }
    int ans = 0;
    for(int i = 1; i <= n; i++) ans += dp[a[i]];
    cout << ans % MOD; 
}