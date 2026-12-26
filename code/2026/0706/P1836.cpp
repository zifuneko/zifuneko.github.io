#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 205;
// pos 及更高位的数码和为 sum，限制为 lim 时（自由/受限），其所有可能数对于答案的贡献。
int n, dp[N][N][2], num[N];
int dfs(int pos, int sum, bool lim) {
    if(pos == 0) return sum;
    if(dp[pos][sum][lim] != -1) return dp[pos][sum][lim];
    int ans = 0, up = (lim ? num[pos] : 9);
    for(int x = 0; x <= up; x++)
        ans += dfs(pos - 1, sum + x, (x == up) && lim);
    return dp[pos][sum][lim] = ans;
}

int solve(int x) {
    memset(dp, -1, sizeof dp);
    int len = 0;
    while(x) num[++len] = x % 10, x /= 10;
    return dfs(len, 0, 1);
}

signed main() {
    ios::sync_with_stdio(false);
    cin >> n;
    cout << solve(n);
    return 0;
}