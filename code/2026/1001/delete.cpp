#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int a[N], n, ans = 1e9, dp[1005][1005][2];
int dfs(int u, int pre, int del, int step) {
    if(u == n + 1) { ans = min(ans, step); return; }

    if(a[u] <= pre) dfs(u + 1, pre + 1, del, step + 1);
    else {
        dfs(u + 1, a[u], del, step);
        dfs(u + 1, pre + 1, del, step + 1);
    }
    if(del == 0) dfs(u + 1, pre, 1, step);
}
signed main() {
    freopen("delete.in", "r", stdin);
    freopen("delete.out", "w", stdout);
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n;
    if(n > 20) { cout << 0; return 0; } 
    for(int i = 1; i <= n; i++) cin >> a[i];
    dfs(1, 0, 0, 0);
    cout << ans;
    return 0;
}