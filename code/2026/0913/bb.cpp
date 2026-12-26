#include<bits/stdc++.h>
#define int long long
using namespace std;

// dp[u][0/1] 表示选/不选 u，该子树下最多的合法边有多少条
const int N = 2e5 + 5;
int n, dp[N][2];
vector<int> G[N];

void dfs(int u, int pre) {
    if(G[u].size() == 1) dp[u][0] = dp[u][1] = 1;
    for(int v : G[u]) if(v != pre) {
        dfs(v, u);
        dp[u][0] += dp[v][1];
        dp[u][1] += dp[v][0];
    }
}

signed main() {
    // freopen("par3ocen.in", "r", stdin);
    // // freopen("route.out", "w", stdout);
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1, 0);
    cout << max (dp[1][0], dp[1][1]);

    return 0;
}