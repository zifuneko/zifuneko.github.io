#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2005;
int x[150], y[150], dp[N][N];
signed main() {
    int n, m; cin >> n >> m;
    string s; cin >> s;
    s = ' ' + s;
    for(int i = 1; i <= n; i++) {
        char c; cin >> c;
        cin >> x[c] >> y[c];
    }
    memset(dp, 0x3f, sizeof(dp));
    for(int i = 1; i <= m; i++) dp[i][i] = 0;
    for(int i = 1; i <= m + 1; i++) dp[i][i - 1] = 0;
    for(int len = 2; len <= m; len++)
        for(int i = 1; i + len - 1 <= m; i++) {
            int j = i + len - 1;
            dp[i][j] = min(dp[i][j], dp[i + 1][j] + min(x[s[i]], y[s[i]]));
            dp[i][j] = min(dp[i][j], dp[i][j - 1] + min(x[s[j]], y[s[j]]));
            if(s[i] == s[j]) dp[i][j] = min(dp[i][j], dp[i + 1][j - 1]);
        }
    cout << dp[1][m];
    return 0;
}
