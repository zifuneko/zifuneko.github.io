
#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    cin.tie(0)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        string s; cin >> s;
        vector<int> x(n), y(n - 1);
        // dp[i][j] 表示第 i 天最终是 S(0)/R(1) 得到的最大幸福感
        vector<vector<int>> dp(n, vector<int>(2, -1e18));
        for(int i = 0; i < n; i++) cin >> x[i];
        for(int i = 0; i < n - 1; i++) cin >> y[i];
        reverse(s.begin(), s.end());
        reverse(x.begin(), x.end());
        reverse(y.begin(), y.end());

        if(s[0] == 'S') dp[0][0] = 0, dp[0][1] = -x[0];
        else dp[0][1] = 0, dp[0][0] = -x[0];
        for(int i = 1; i < n; i++) {
            if(s[i] == 'R') {
                dp[i][1] = max(dp[i - 1][1], dp[i - 1][0] + y[i - 1]);
                dp[i][0] = max(dp[i - 1][1], dp[i - 1][0]) - x[i];
            } else {
                dp[i][0] = max(dp[i - 1][1], dp[i - 1][0]);
                dp[i][1] = max(dp[i - 1][1], dp[i - 1][0] + y[i - 1]) - x[i];
            }
        }
        cout << max(dp[n - 1][0], dp[n - 1][1]) << "\n";
    }
    return 0;
}

