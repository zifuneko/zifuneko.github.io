#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 105;
// dp[i][j] 表示处理 s[i...j] 可以得到的最短折叠
int n, dp[N][N], bit[N];
string s;

bool check(int l, int r, int siz) {
    for(int i = l; i + siz <= r; i++)
        if(s[i] != s[i + siz]) return false;
    return true;
}
signed main() {
    cin >> s; s = ' ' + s;
    n = s.size() - 1;
    memset(dp, 0x3f, sizeof dp);
    for(int i = 1; i <= n; i++) dp[i][i] = 1;
    for(int i = 1; i < 10; i++) bit[i] = 1;
    for(int i = 10; i < 100; i++) bit[i] = 2;
    for(int len = 2; len <= n; len++)
        for(int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            for(int k = i; k < j; k++) dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j]);
            for(int siz = 1; siz <= len / 2; siz++)
                if((j - i + 1) % siz != 0) continue;
                else if(check(i, j, siz)) dp[i][j] = min(dp[i][j], dp[i][i + siz - 1] + 2 + bit[len / siz]);
        }
    cout << dp[1][n];
    return 0;
}