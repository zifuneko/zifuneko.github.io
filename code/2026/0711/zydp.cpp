#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = (1 << 9);
int n, K, dp[10][82][N], cnt[N];
bool slv(int x) { return (x & (x << 1)) == 0; }

bool check(int a, int b) {
    if (a & b) return false;
    if ((a << 1) & b) return false;
    if ((a >> 1) & b) return false;
    return true;
}

// dp[i][j][k] 表示前 i 行摆放 j 个国王，第 i 行状态为 k 能得到的方案数
signed main() {
    cin >> n >> K;
    vector<int> pos;
    for(int i = 0; i < (1 << n); i++) if(slv(i)) pos.push_back(i), cnt[i] = __builtin_popcount(i);

    dp[0][0][0] = 1;
    for(int i = 1; i <= n; i++) 
        for(int pre : pos)
            for(int cur : pos)
                if(check(pre, cur))
                    for(int k = 0; k <= K - cnt[cur]; k++)
                        dp[i][k + cnt[cur]][cur] += dp[i - 1][k][pre];
    int ans = 0;
    for(int i : pos) ans += dp[n][K][i];
    cout << ans;
    return 0;
}