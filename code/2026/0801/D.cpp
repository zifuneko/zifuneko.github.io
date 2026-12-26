#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 505;
struct Edge { int u, v, w; };
vector<Edge> E;
int dp[MAX][MAX];
signed main() {
    int n, m; cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        E.push_back({u, v, w});
    }
    // dp[i][j] 表示走了 i 条边到达 j 时的最小费用
    memset(dp, 0x3f, sizeof(dp));
    dp[0][1] = 0;
    for(int i = 0; i < n / 2 - 1; i++) 
        for(auto [u, v, w] : E)
            dp[i + 1][v] = min(dp[i + 1][v], dp[i][u] + w);
    int ans = 1e18;
    for(int i = 1; i <= n / 2; i++) ans = min(dp[i][n], ans);
    cout << (ans == 1e18 ? -1 : ans);

    return 0;
}