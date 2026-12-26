
#include<bits/stdc++.h>
using namespace std;

const int N = 105;
const int INF = 1e9;
// dp[i][j] 表示*允许*第 i 束花摆到第 j 个花瓶时的最大美学值
int a[N][N], dp[N][N];
pair<int, int> from[N][N];
int main() {
    int f, v; cin >> f >> v;
    for(int i = 1; i <= f; i++)
        for(int j = 1; j <= v; j++)
            cin >> a[i][j];

    for(int i = 1; i <= f; i++)
        for(int j = 0; j <= v; j++)
            dp[i][j] = -INF;

    for(int i = 1; i <= f; i++)
        for(int j = i; j <= v; j++)
            if(dp[i - 1][j - 1] + a[i][j] >= dp[i][j - 1])
                dp[i][j] = dp[i - 1][j - 1] + a[i][j],
                from[i][j] = {i - 1, j - 1};
            else dp[i][j] = dp[i][j - 1],
                from[i][j] = {i, j - 1};

    cout << dp[f][v] << endl;
    vector<int> path(f + 1);
    for(int i = f, j = v; i; ) {
        int pre_i = from[i][j].first, pre_j = from[i][j].second;
        if(pre_i == i - 1) path[i] = j;
        i = pre_i, j = pre_j;
    } for(int i = 1; i <= f; i++) cout << path[i] << ' ';

    return 0;
}