
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
// dp[i] 不处理前导 0 时为满 𝑖 位的数中每个数字出现的次数
int dp[15], a[15], ans1[15], ans2[15], p[15];

void solve(int n, int *ans) {
    int tmp = n, len = 0;
    while(tmp) a[++len] = tmp % 10, tmp /= 10;
    for(int i = len; i >= 1; i--) {
        for(int j = 0; j < 10; j++) ans[j] += dp[i - 1] * a[i];
        for(int j = 0; j < a[i]; j++) ans[j] += p[i - 1];
        n -= p[i - 1] * a[i]; // 减去最高位
        ans[a[i]] += n + 1; 
        ans[0] -= p[i - 1];
    }
}

void init() {
    p[0] = 1;
    for(int i = 1; i <= 12; i++) 
        dp[i] = 10 * dp[i - 1] + p[i - 1], p[i] = p[i - 1] * 10;
}

signed main() {
    int l, r; cin >> l >> r;
    init();
    solve(r, ans1), solve(l - 1, ans2);
    for(int i = 0; i < 10; ++i) cout << ans1[i] - ans2[i] << ' ';
    return 0;
}