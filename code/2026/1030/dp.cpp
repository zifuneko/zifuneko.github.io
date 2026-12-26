#include<bits/stdc++.h>
using namespace std;

const int N = 105, INF = 1e9, M = 1e5 + 5;
int n, T, v[N], c[N], ans = INF;
int f[M], dp[N][M];

void dfs(int i, int sum, int cnt) {
    if(dp[i][sum] <= cnt) return;
    dp[i][sum] = cnt;
    if(i > n) {
        if(sum < T) return;
        if(f[sum - T] != INF) ans = min(ans, cnt + f[sum - T]);
        return;
    } for(int k = 0; k <= c[i]; k++) dfs(i + 1, sum + k * v[i], cnt + k);
}

signed main() {
    cin >> n >> T;
    for(int i = 1; i <= n; i++) cin >> v[i];
    for(int i = 1; i <= n; i++) cin >> c[i];

    memset(dp, 0x3f, sizeof(dp));
    fill(f, f + M, INF);
    f[0] = 0;

    for(int i = 1; i <= n; i++) {
        for(int j = v[i]; j <= M - 5; j++) {
            f[j] = min(f[j], f[j - v[i]] + 1);
        }
    }

    dfs(1, 0, 0);

    cout << (ans == INF ? -1 : ans) << '\n';
    return 0;
}