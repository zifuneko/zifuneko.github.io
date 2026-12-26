
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e3 + 5;
// dp[i][j] 表示 i 的子树的得到 j 个用户的最大利润
struct Edge { int v, w; };
vector<Edge> G[N];
int n, m, val[N], dp[N][N], siz[N];
void dfs(int u, int pre) {
    dp[u][0] = 0;
    if(u > n - m) { 
        dp[u][1] = val[u];
        siz[u] = 1;
        return; 
    }
    for(auto [v, w] : G[u]) 
        if(v != pre) {
            dfs(v, u); 
            for(int i = siz[u]; i >= 0; i--) 
                for(int j = 1; j <= siz[v]; j++)
                    dp[u][i + j] = max(dp[u][i + j], dp[u][i] + dp[v][j] - w);
            siz[u] += siz[v];
        }
}

signed main() {
    cin >> n >> m;
    for(int i = 1; i <= n - m; i++) {
        int k; cin >> k;
        for(int j = 1; j <= k; j++) {
            int a, c; cin >> a >> c;
            G[i].push_back({a, c});
            G[a].push_back({i, c});
        }
    }
    for(int i = n - m + 1; i <= n; i++) cin >> val[i];
    memset(dp, -0x3f, sizeof(dp));
    dp[1][0] = 0;
    dfs(1, 0);
    for(int i = m; i >= 0; i--)
        if(dp[1][i] >= 0) cout << i, exit(0);
    return 0;
}
