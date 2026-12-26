
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 305;
const int INF = 1e9;
// dp[i][j] 表示涂 [i, j] 最少涂色次数
int s[N], dp[N][N];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int n; cin >> n;
    for(int i = 0; i < n; i++) cin >> s[i];
    memset(dp, 0x3f, sizeof dp);
    for(int i = 0; i < n; i++) dp[i][i] = 1;
    for(int len = 2; len <= n; len++)
        for(int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            if(s[i] == s[j]) dp[i][j] = min(dp[i + 1][j], dp[i][j - 1]);
            for(int k = i; k < j; k++) dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j]);
        }
    cout << dp[0][n - 1];
    
    return 0;
}