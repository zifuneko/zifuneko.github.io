
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2e5 + 5;
// dp[][j] 表示0选最大，1选次大，2不选的最大值
int a[MAX], dp[MAX][3];
vector<int> val[MAX];
signed main()
{
    ios::sync_with_stdio(false);
    int n, m; cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) {
        int x, y; cin >> x >> y;
        val[x].push_back(y);
    }
    for(int i = 1; i < n; i++) sort(val[i].begin(), val[i].end(), greater<int>());
    for(int i = 1; i <= n; i++) {
        if(val[i].size()) dp[i][0] = max({dp[i - 1][0], dp[i - 1][1], dp[i - 1][2]}) + val[i][0];
        if(val[i].size() > 1) dp[i][1] = max({dp[i - 1][0], dp[i - 1][1], dp[i - 1][2]}) + val[i][1];
        dp[i][2] = max({dp[i - 1][0], dp[i - 1][1], dp[i - 1][2]}) + a[i];
        if(val[i - 1].size()) dp[i][2] = max({dp[i][2], max(dp[i - 1][1], dp[i - 1][2]) + val[i - 1][0]});
        if(val[i - 1].size() > 1) dp[i][2] = max({dp[i][2], max(dp[i - 1][0], dp[i - 1][2]) + val[i - 1][1]});
    }
    cout << max({dp[n][0], dp[n][1], dp[n][2]}) << endl;
    return 0;
}