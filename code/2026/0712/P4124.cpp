#include <bits/stdc++.h>
#define int long long
using namespace std;

// 处理到 u 位，前一位是 a，前两位是 b，是否 ok 已经连续
int dp[12][11][11][2][2][2], f[12];
int dfs(int u, int a, int b, int ok, int has4, int has8, bool limit) {
    if (has4 && has8) return 0;
    if(u > 11) return ok;
    
    if(!limit && dp[u][a][b][ok][has4][has8] != -1) return dp[u][a][b][ok][has4][has8];
    int up = limit ? f[u] : 9;
    int ans = 0;
    for(int i = (u == 1 ? 1 : 0); i <= up; i++)
        if(!(has4 && has8)) ans += dfs(u + 1, b, i, ok || (a == b && b == i), has4 || (i == 4), has8 || (i == 8), limit && (i == f[u]));
    if(!limit) dp[u][a][b][ok][has4][has8] = ans;
    return ans;
}

signed main() {
    int l, r;
    cin >> l >> r;

    memset(dp, -1, sizeof(dp));
    int tmp = --l; for(int i = 11; i >= 1; i--, tmp /= 10) f[i] = tmp % 10;
    int ansl = dfs(1, 10, 10, 0, 0, 0, 1);

    memset(dp, -1, sizeof(dp));
    tmp = r; for(int i = 11; i >= 1; i--, tmp /= 10) f[i] = tmp % 10;
    int ansr = dfs(1, 10, 10, 0, 0, 0, 1);
    
    cout << ansr - ansl;
    return 0;
}
